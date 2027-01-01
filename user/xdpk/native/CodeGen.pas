// XD Pascal - native x86-64 compiler for KolibriOS64
// Copyright (c) 2009-2010, 2019-2020, Vasiliy Tereshkov

{$I-}
{$H-}

unit CodeGen;

interface

uses Common;

const
  MAXCODESIZE = MAXIMAGEBYTES - 2048;

  MAXROUTINES = 2 * MAXIDENTS + 1;
  MAXLINES = 65536;

type
  TRoutine = record
    Name: TString;
    UnitIndex, CodeStart, CodeEnd, DataStart, DataEnd: Integer;
    FirstRef, NewCode, RemovedData: Integer;
    Live: Boolean;
  end;
  TSourceLine = record
    Owner, Offset, Line: Integer;
  end;

var
  Routine: array[1..MAXROUTINES] of TRoutine;
  Lines: array[1..MAXLINES] of TSourceLine;
  NumRoutines, NumLines: Integer;
  DebugInfo: Boolean;
  Code: PImageBuffer;

procedure InitializeCodeGen;
procedure FinalizeCodeGen;
procedure AssembleImage(Stub: Pointer; HeaderSize, Padding: Integer);
function GetCodeSize: LongInt;
procedure PushConst(Value: LongInt);
procedure PushRealConst(Value: Double);
procedure PushRelocConst(Value: LongInt; RelocType: TRelocType);
procedure BeginRoutine(const Name: TString; UnitIndex: Integer);
procedure EndRoutine;
procedure RecordLine(Line: Integer);
procedure LinkRoutines(var Entry: Integer; Smart: Boolean);
procedure PushFunctionResult(ResultType: Integer);
procedure PushVarPtr(Addr: Integer; Scope: TScope; DeltaNesting: Byte; RelocType: TRelocType);
procedure DerefPtr(DataType: Integer);
procedure GetArrayElementPtr(ArrType: Integer; Checked: Boolean);
procedure CopyOpenParam(Offset, ItemSize: Integer);
procedure GetFieldPtr(Offset: Integer);
procedure GetCharAsTempString(Depth: Integer);
procedure SaveStackTopToEAX;
procedure RestoreStackTopFromEAX;
procedure SaveStackTopToEDX;
procedure RestoreStackTopFromEDX;
procedure RaiseStackTop(NumItems: Byte);
procedure DiscardStackTop(NumItems: Byte);
procedure DuplicateStackTop;
procedure SaveCodePos;
procedure GenerateIncDec(proc: TPredefProc; Size: Byte; BaseTypeSize: Integer = 0; HasStep: Boolean = FALSE);
procedure GenerateRound(TruncMode: Boolean);
procedure GenerateDoubleFromInteger(Depth: Byte);
procedure GenerateDoubleFromSingle;
procedure GenerateSingleFromDouble;
procedure GenerateMathFunction(func: TPredefProc; ResultType: Integer);
procedure GenerateUnaryOperator(op: TTokenKind; ResultType: Integer);
procedure GenerateByteOffset(Subtract, BaseOnLeft: Boolean);
procedure GenerateBinaryOperator(op: TTokenKind; ResultType: Integer);
procedure GenerateRelation(rel: TTokenKind; ValType: Integer);
procedure GenerateAssignment(DesignatorType: Integer);
procedure GenerateForAssignmentAndNumberOfIterations(CounterType: Integer; Down: Boolean);
procedure GenerateStructuredAssignment(DesignatorType: Integer);
procedure GenerateInterfaceFieldAssignment(Offset: Integer; PopValueFromStack: Boolean; Value: LongInt; RelocType: TRelocType);
procedure GenerateNativeCall(const Signature: TSignature; Target: Integer; Indirect: Boolean);
procedure GenerateNativeEntry(const Signature: TSignature);
procedure GenerateImportFuncStub(EntryPoint: LongInt);
procedure GenerateCall(EntryPoint: LongInt; CallerNesting, CalleeNesting: Integer);
procedure GenerateIndirectCall(CallAddressDepth: Integer);
procedure GenerateReturn(TotalParamsSize, Nesting: Integer);
procedure GenerateForwardReference;
procedure GenerateForwardResolution(CodePos: Integer; RoutineJump: Boolean = FALSE);
procedure GenerateIfCondition;
procedure GenerateIfProlog;
procedure GenerateElseProlog;
procedure GenerateIfElseEpilog;
procedure GenerateCaseProlog;
procedure GenerateCaseEpilog(NumCaseStatements: Integer);
procedure GenerateCaseEqualityCheck(Value: LongInt);
procedure GenerateCaseRangeCheck(Value1, Value2: LongInt);
procedure GenerateCaseStatementProlog;
procedure GenerateCaseStatementEpilog;
procedure GenerateWhileCondition;
procedure GenerateWhileProlog;
procedure GenerateWhileEpilog;
procedure GenerateRepeatCondition;
procedure GenerateRepeatProlog;
procedure GenerateRepeatEpilog;
procedure GenerateForCondition;
procedure GenerateForProlog;
procedure GenerateForEpilog(CounterType: Integer; Down: Boolean);
procedure GenerateGotoProlog;
procedure GenerateGoto(LabelIndex: Integer);
procedure GenerateGotoEpilog;
procedure GenerateShortCircuitProlog(op: TTokenKind);
procedure GenerateShortCircuitEpilog;
procedure GenerateNestedProcsProlog;
procedure GenerateNestedProcsEpilog;
procedure GenerateFPUInit;
procedure GenerateStackFrameProlog(PreserveRegs: Boolean);
procedure GenerateStackFrameEpilog(TotalStackStorageSize: LongInt; PreserveRegs: Boolean);
procedure GenerateBreakProlog(LoopNesting: Integer);
procedure GenerateBreakCall(LoopNesting: Integer);
procedure GenerateBreakEpilog(LoopNesting: Integer);
procedure GenerateContinueProlog(LoopNesting: Integer);
procedure GenerateContinueCall(LoopNesting: Integer);
procedure GenerateContinueEpilog(LoopNesting: Integer);
procedure GenerateExitProlog;
procedure GenerateExitCall;
procedure GenerateExitEpilog;

implementation

const
  MAXRELOCS         = 4 * 1024 * 1024;
  MAXGOTOS          = 100;
  MAXLOOPNESTING    = 20;
  MAXBREAKCALLS     = 100;

type
  TRelocatable = record
    RelocType: TRelocType;
    Pos: LongInt;
    Value, Next: LongInt;
  end;

  TRelocVector = array [1..MAXRELOCS] of TRelocatable;
  PRelocVector = ^TRelocVector;

  TGoto = record
    Pos: LongInt;
    LabelIndex: Integer;
    ForLoopNesting: Integer;
  end;

  TBreakContinueExitCallList = record
    NumCalls: Integer;
    Pos: array [1..MAXBREAKCALLS] of LongInt;
  end;

  TRegister = (EAX, ECX, EDX, ESI, EDI, EBP);

var
  CodePosStack: array [0..1023] of Integer;
  CodeSize, CodePosStackTop: Integer;


  CodeCapacity, RelocCapacity: Integer;
  Reloc: PRelocVector;
  NumRelocs: Integer;

  Gotos: array [1..MAXGOTOS] of TGoto;
  NumGotos: Integer;

  BreakCall, ContinueCall: array [1..MAXLOOPNESTING] of TBreakContinueExitCallList;
  ExitCall: TBreakContinueExitCallList;

// Reuse the linked code allocation. No relocation or instruction access
// is allowed after this point. CodeSize remains the length in bytes.
procedure AssembleImage(Stub: Pointer; HeaderSize, Padding: Integer);
var
  EndCode, EndPad: Integer;
begin
EndCode := HeaderSize + CodeSize;
EndPad := EndCode + Padding;
Code := PImageBuffer(GrowBuffer(Code, CodeSize, EndPad + InitializedGlobalDataSize, CodeCapacity));
Move(Code^[0], Code^[HeaderSize], CodeSize);
Move(PChar(Stub)^, Code^[0], HeaderSize);
if Padding > 0 then FillChar(Code^[EndCode], Padding, #0);
if InitializedGlobalDataSize > 0 then
  Move(InitializedGlobalData^[0], Code^[EndPad], InitializedGlobalDataSize);
end;

procedure FinalizeCodeGen;
begin
if Code <> nil then FreeMem(Code);
if Reloc <> nil then FreeMem(Reloc);
end;

procedure InitializeCodeGen;
begin
Code := nil;
Reloc := nil;
CodeCapacity := 0;
RelocCapacity := 0;
CodeSize         := 0;
CodePosStackTop  := 0;
NumRelocs        := 0;
NumRoutines      := 0;
NumLines         := 0;
NumGotos         := 0;
end;

function GetCodeSize: LongInt;
begin
Result := CodeSize;
end;

procedure Gen(b: Byte);
begin
if CodeSize >= MAXCODESIZE then Error('Maximum code size exceeded');
if CodeSize >= CodeCapacity then
  Code := PImageBuffer(GrowBuffer(Code, CodeSize, CodeSize + 1, CodeCapacity));
Code^[CodeSize] := b;
Inc(CodeSize);
end;

procedure GenNew(b: Byte);
begin
Gen(b);
end;

procedure GenAt(Pos: LongInt; b: Byte);
begin
Code^[Pos] := b;
end;

procedure GenWord(w: Integer);
var
  i: Integer;
begin
for i := 1 to 2 do
  begin
  Gen(Byte(w and $FF));
  w := w shr 8;
  end;
end;

procedure GenWordAt(Pos: LongInt; w: Integer);
var
  i: Integer;
begin
for i := 0 to 1 do
  begin
  GenAt(Pos + i, Byte(w and $FF));
  w := w shr 8;
  end;
end;

procedure GenDWord(dw: LongInt);
var
  i: Integer;
begin
for i := 1 to 4 do
  begin
  Gen(Byte(dw and $FF));
  dw := dw shr 8;
  end;
end;

procedure GenDWordAt(Pos: LongInt; dw: LongInt);
var
  i: Integer;
begin
for i := 0 to 3 do
  begin
  GenAt(Pos + i, Byte(dw and $FF));
  dw := dw shr 8;
  end;
end;

procedure AddReloc(Pos, dw: LongInt; RelocType: TRelocType);
begin
Inc(NumRelocs);
if NumRelocs > MAXRELOCS then
  Error('Maximum number of relocations exceeded');
if NumRelocs * SizeOf(TRelocatable) > RelocCapacity then
  Reloc := PRelocVector(GrowBuffer(Reloc, (NumRelocs - 1) * SizeOf(TRelocatable),
    NumRelocs * SizeOf(TRelocatable), RelocCapacity));
Reloc^[NumRelocs].RelocType := RelocType;
Reloc^[NumRelocs].Pos := Pos;
Reloc^[NumRelocs].Value := dw;
end;

procedure GenRelocDWord(dw: LongInt; RelocType: TRelocType);
begin
AddReloc(CodeSize, dw, RelocType);
GenDWord(dw);
end;

procedure GenPushReg(Reg: TRegister);
begin
case Reg of
  EAX: GenNew($50);            // push eax
  ECX: GenNew($51);            // push ecx
  EDX: GenNew($52);            // push edx
  ESI: GenNew($56);            // push esi
  EDI: GenNew($57);            // push edi
  EBP: GenNew($55)             // push ebp
else
  Error('Internal fault: Illegal register');
end;
end;

procedure GenPopReg(Reg: TRegister);
begin
case Reg of
  EAX: Gen($58);
  ECX: Gen($59);
  EDX: Gen($5A);
  ESI: Gen($5E);
  EDI: Gen($5F);
  EBP: Gen($5D);
end;
end;

procedure PushConst(Value: LongInt);
begin
Gen($68); GenDWord(Value);
end;

procedure PushRealConst(Value: Double);
type TBits = array[0..1] of Integer;
     PBits = ^TBits;
var Bits: PBits;
begin
Bits := PBits(@Value);
Gen($48); Gen($B8); GenDWord(Bits^[0]); GenDWord(Bits^[1]); // movabs rax, bits
Gen($50);
end;

procedure PushRelocConst(Value: LongInt; RelocType: TRelocType);
begin
// R14 points to Code^[0], R15 to the data segment. Use RSI as scratch
// so a pending structured argument in RAX survives address generation.
Gen($49); Gen($8D);
if RelocType = CODERELOC then Gen($B6) else Gen($B7);
GenRelocDWord(Value, RelocType);
Gen($56);
end;

{ Each outer routine owns its nested bodies and local constants. Keep them
  together, since a nested body can access the enclosing frame by static
  link. Declarations between routines belong to the unit, not either body. }
procedure BeginRoutine(const Name: TString; UnitIndex: Integer);
begin
if NumRoutines = MAXROUTINES then Error('Too many routines');
Inc(NumRoutines);
Routine[NumRoutines].Name := Name;
Routine[NumRoutines].UnitIndex := UnitIndex;
Routine[NumRoutines].CodeStart := CodeSize;
Routine[NumRoutines].DataStart := InitializedGlobalDataSize;
Routine[NumRoutines].FirstRef := 0;
Routine[NumRoutines].Live := FALSE;
end;

procedure EndRoutine;
begin
Routine[NumRoutines].CodeEnd := CodeSize;
Routine[NumRoutines].DataEnd := InitializedGlobalDataSize;
end;

procedure RecordLine(Line: Integer);
begin
if not DebugInfo then Exit;
if NumLines > 0 then
  if (Lines[NumLines].Owner = NumRoutines) and (Lines[NumLines].Line = Line) then Exit;
if NumLines = MAXLINES then Error('Too many source locations');
Inc(NumLines);
Lines[NumLines].Owner := NumRoutines;
Lines[NumLines].Line := Line;
Lines[NumLines].Offset := CodeSize - Routine[NumRoutines].CodeStart;
end;

function CodeOwner(Pos: Integer): Integer;
var
  Bottom, Top, Mid: Integer;
begin
Bottom := 1;
Top := NumRoutines;
while Bottom < Top do
  begin
  Mid := (Bottom + Top) div 2;
  if Routine[Mid].CodeEnd <= Pos then Bottom := Mid + 1 else Top := Mid;
  end;
if (Pos < Routine[Bottom].CodeStart) or (Pos >= Routine[Bottom].CodeEnd) then
  Error('Invalid code reference');
Result := Bottom;
end;

{ Mark each routine once, even with a recursive cycle. An address passed
  as a callback keeps the target alive just like a direct CALL. Negative
  targets refer to the fixed startup table preceding the code. }
procedure MarkRoutines(Entry: Integer; Smart: Boolean);
var
  Queue: array[1..MAXROUTINES] of Integer;
  Head, Tail, i, Owner, Target: Integer;
begin
for i := 1 to NumRelocs do
  begin
  Owner := CodeOwner(Reloc^[i].Pos);
  Reloc^[i].Next := Routine[Owner].FirstRef;
  Routine[Owner].FirstRef := i;
  end;
if not Smart then
  begin
  for i := 1 to NumRoutines do Routine[i].Live := TRUE;
  Exit;
  end;
Head := 1;
Tail := 1;
Queue[1] := CodeOwner(Entry);
Routine[Queue[1]].Live := TRUE;
while Head <= Tail do
  begin
  i := Routine[Queue[Head]].FirstRef;
  Inc(Head);
  while i <> 0 do
    begin
    if (Reloc^[i].RelocType in [CODERELOC, RELATIVERELOC]) and (Reloc^[i].Value >= 0) then
      begin
      Target := CodeOwner(Reloc^[i].Value);
      if not Routine[Target].Live then
        begin
        Routine[Target].Live := TRUE;
        Inc(Tail);
        Queue[Tail] := Target;
        end;
      end;
    i := Reloc^[i].Next;
    end;
  end;
end;

function NewCodeAddress(Pos: Integer): Integer;
var
  Owner: Integer;
begin
if Pos < 0 then Result := Pos
else
  begin
  Owner := CodeOwner(Pos);
  Result := Routine[Owner].NewCode + Pos - Routine[Owner].CodeStart;
  end;
end;

function NewDataAddress(Pos: Integer): Integer;
var
  Bottom, Top, Mid: Integer;
begin
{ Find the last complete block of local data before this byte. The
  original relative order of all retained initialized data is preserved. }
Bottom := 0;
Top := NumRoutines;
while Bottom < Top do
  begin
  Mid := (Bottom + Top + 1) div 2;
  if Routine[Mid].DataEnd <= Pos then Bottom := Mid else Top := Mid - 1;
  end;
Result := Pos;
if Bottom > 0 then Dec(Result, Routine[Bottom].RemovedData);
end;

procedure LinkRoutines(var Entry: Integer; Smart: Boolean);
var
  i, Ref, Start, Len, Removed, Cursor, Value, Pos: Integer;
begin
MarkRoutines(Entry, Smart);
Removed := 0;
Cursor := 0;
CodeSize := 0;
for i := 1 to NumRoutines do
  begin
  Routine[i].NewCode := CodeSize;
  if Routine[i].Live then
    begin
    Start := Routine[i].CodeStart;
    Len := Routine[i].CodeEnd - Start;
    if Len > 0 then Move(Code^[Start], Code^[CodeSize], Len);
    Inc(CodeSize, Len);
    end
  else
    begin
    Len := Routine[i].DataStart - Cursor;
    if Len > 0 then Move(InitializedGlobalData^[Cursor], InitializedGlobalData^[Cursor - Removed], Len);
    Cursor := Routine[i].DataEnd;
    Inc(Removed, Cursor - Routine[i].DataStart);
    end;
  Routine[i].RemovedData := Removed;
  end;
Len := InitializedGlobalDataSize - Cursor;
if Len > 0 then Move(InitializedGlobalData^[Cursor], InitializedGlobalData^[Cursor - Removed], Len);
Dec(InitializedGlobalDataSize, Removed);

Entry := NewCodeAddress(Entry);
for i := 1 to NumRoutines do
  if Routine[i].Live then
    begin
    Ref := Routine[i].FirstRef;
    while Ref <> 0 do
      begin
      Pos := Routine[i].NewCode + Reloc^[Ref].Pos - Routine[i].CodeStart;
      Value := Reloc^[Ref].Value;
      case Reloc^[Ref].RelocType of
        CODERELOC:     Value := NewCodeAddress(Value);
        RELATIVERELOC: Value := NewCodeAddress(Value) - (Pos + 4);
        INITDATARELOC: Value := NewDataAddress(Value);
        UNINITDATARELOC: Inc(Value, InitializedGlobalDataSize)
      else
        Error('Internal fault: Illegal relocation type');
      end;
      GenDWordAt(Pos, Value);
      Ref := Reloc^[Ref].Next;
      end;
    end;
end;

procedure PushFunctionResult(ResultType: Integer);
begin
// Native doubles occupy one slot. A structured result always returns a
// full-width destination address, even for a one- or two-byte record.
if Types[ResultType].Kind = BOOLEANTYPE then
  begin
  GenNew($83); Gen($E0); Gen($01);                                       // and eax, 1
  end
else if not (Types[ResultType].Kind in StructuredTypes) then
  case TypeSize(ResultType) of

    1: if Types[ResultType].Kind in UnsignedTypes then
         begin
         GenNew($0F); Gen($B6); Gen($C0);                                // movzx eax, al
         end
       else
         begin
         GenNew($0F); Gen($BE); Gen($C0);                                // movsx eax, al
         end;

    2: if Types[ResultType].Kind in UnsignedTypes then
         begin
         GenNew($0F); Gen($B7); Gen($C0);                                // movzx eax, ax
         end
       else
         begin
         GenNew($0F); Gen($BF); Gen($C0);                                // movsx eax, ax
         end;

  end; // case

GenPushReg(EAX);                                                         // push eax
end;

procedure PushVarPtr(Addr: Integer; Scope: TScope; DeltaNesting: Byte; RelocType: TRelocType);
const
  StaticLinkAddr = 2 * 8;
var
  i: Integer;
begin
// EAX must be preserved

case Scope of
  GLOBAL:                                     // Global variable
    PushRelocConst(Addr, RelocType);

  LOCAL:
    begin
    if DeltaNesting = 0 then                  // Strictly local variable
      begin
      Gen($48); GenNew($8D); Gen($B5); GenDWord(Addr);                       // lea esi, [ebp + Addr]
      end
    else                                      // Intermediate level variable
      begin
      Gen($48); GenNew($8B); Gen($75); Gen(StaticLinkAddr);                  // mov esi, [ebp + StaticLinkAddr]
      for i := 1 to DeltaNesting - 1 do
        begin
        Gen($48); GenNew($8B); Gen($76); Gen(StaticLinkAddr);                // mov esi, [esi + StaticLinkAddr]
        end;
      Gen($48); GenNew($8D); Gen($B6); GenDWord(Addr);                       // lea esi, [esi + Addr]
      end;
    GenPushReg(ESI);                                               // push esi
    end;

end; // case
end;

procedure DerefPtr(DataType: Integer);
begin
Gen($5E);
case TypeSize(DataType) of
  1,2: begin
    Gen($0F);
    if Types[DataType].Kind in UnsignedTypes then Gen($B5 + TypeSize(DataType))
    else Gen($BD + TypeSize(DataType));
    Gen($06);
  end;
  4: begin Gen($8B); Gen($06) end;
  8: begin Gen($48); Gen($8B); Gen($06) end;
else Error('Invalid load width')
end;
Gen($50);
end;

// The data slot is immediately above the length slot. Value parameters
// own a private heap block until the common return path (including Exit).
procedure CopyOpenParam(Offset, ItemSize: Integer);
begin
Gen($8B); Gen($85); GenDWord(Offset - 8);               // mov eax,[rbp+offset-8]
Gen($69); Gen($C0); GenDWord(ItemSize);                 // imul eax,eax,itemsize
Gen($50); Gen($50);                                     // save byte count, pass it to allocate
GenerateCall(69 - 2048, 1, 1);
Gen($59);                                               // pop rcx
Gen($48); Gen($8B); Gen($B5); GenDWord(Offset);         // mov rsi,[rbp+offset]
Gen($48); Gen($89); Gen($85); GenDWord(Offset);         // mov [rbp+offset],rax
Gen($48); Gen($89); Gen($C7); Gen($F3); Gen($A4);       // mov rdi,rax / rep movsb
end;

procedure GetArrayElementPtr(ArrType: Integer; Checked: Boolean);
var Index: Integer;
begin
Index := Types[ArrType].IndexType;
if Checked and IsOpen(ArrType) then Gen($59);           // pop rcx (element count)
Gen($58); Gen($5E);
Gen($2D); GenDWord(LowBound(Index));
if Checked then
  begin
  // One unsigned comparison catches negative rebased indices as well.
  if IsOpen(ArrType) then
    begin Gen($39); Gen($C8) end                         // cmp eax,ecx
  else
    begin Gen($3D); GenDWord(HighBound(Index) - LowBound(Index) + 1) end;
  Gen($72); Gen(10);                                    // jb valid
  PushConst(201);
  GenerateCall(64 - 2048, 1, 1);                        // terminate
  end;
Gen($48); Gen($63); Gen($C0); // movsxd rax,eax
Gen($48); Gen($69); Gen($C0); GenDWord(TypeSize(Types[ArrType].BaseType));
Gen($48); Gen($01); Gen($C6); Gen($56);
end;

procedure GetFieldPtr(Offset: Integer);
begin
Gen($48); Gen($81); Gen($04); Gen($24); GenDWord(Offset);
end;
procedure GetCharAsTempString(Depth: Integer);
begin
if (Depth <> 0) and (Depth <> SizeOf(TTargetPointer)) then
  Error('Internal fault: Illegal depth');

GenPopReg(ESI);                                                   // pop esi                  ; Temporary string address

if Depth = SizeOf(TTargetPointer) then
  GenPopReg(ECX);                                                 // pop ecx                  ; Some other string address

GenPopReg(EAX);                                                   // pop eax                  ; Character
GenNew($88); Gen($06);                                            // mov byte ptr [esi], al
GenNew($C6); Gen($46); Gen($01); Gen($00);                        // mov byte ptr [esi + 1], 0
GenPushReg(ESI);                                                  // push esi

if Depth = SizeOf(TTargetPointer) then
  GenPushReg(ECX);                                                // push ecx                  ; Some other string address
end;

procedure SaveStackTopToEAX;
begin
GenPopReg(EAX);                                                    // pop eax
end;

procedure RestoreStackTopFromEAX;
begin
GenPushReg(EAX);                                                   // push eax
end;

procedure SaveStackTopToEDX;
begin
GenPopReg(EDX);                                                    // pop edx
end;

procedure RestoreStackTopFromEDX;
begin
GenPushReg(EDX);                                                   // push edx
end;

procedure RaiseStackTop(NumItems: Byte);
begin
Gen($48); Gen($81); Gen($EC); GenDWord(8 * NumItems);
end;

procedure DiscardStackTop(NumItems: Byte);
begin
Gen($48); Gen($81); Gen($C4); GenDWord(8 * NumItems);
end;

procedure DiscardStackTopAt(Pos: LongInt; NumItems: Byte);
begin
GenAt(Pos,$48); GenAt(Pos+1,$81); GenAt(Pos+2,$C4); GenDWordAt(Pos+3,8*NumItems);
end;

procedure DuplicateStackTop;
begin
Gen($FF); Gen($34); Gen($24);
end;

procedure GenPushToFPU;
begin
Gen($DD); Gen($04); Gen($24);
end;

procedure GenPopFromFPU;
begin
Gen($DD); Gen($1C); Gen($24);
end;
procedure SaveCodePos;
begin
Inc(CodePosStackTop);
CodePosStack[CodePosStackTop] := GetCodeSize;
end;

function RestoreCodePos: LongInt;
begin
Result := CodePosStack[CodePosStackTop];
Dec(CodePosStackTop);
end;

procedure GenerateIncDec(proc: TPredefProc; Size: Byte; BaseTypeSize: Integer = 0; HasStep: Boolean = FALSE);
begin
if HasStep then
  begin
  GenPopReg(EAX); // signed step, evaluated once after the destination
  GenPopReg(ESI);
  if BaseTypeSize <> 0 then
    begin
    Gen($48); Gen($63); Gen($C0); // movsxd rax,eax
    Gen($48); Gen($69); Gen($C0); GenDWord(BaseTypeSize);
    Gen($48); // 64-bit pointer addition/subtraction
    end
  else if Size = 2 then Gen($66);
  if proc = INCPROC then
    begin
    if Size = 1 then Gen($00) else Gen($01);
    end
  else
    begin
    if Size = 1 then Gen($28) else Gen($29);
    end;
  Gen($06); // [rsi], al/ax/eax/rax
  Exit;
  end;
GenPopReg(ESI);                                                       // pop esi

if BaseTypeSize <> 0 then                // Special case: typed pointer
  begin
  Gen($48); GenNew($81);                                                          // ... dword ptr  ...

  case proc of
    INCPROC: Gen($06);                                                  // add ... [esi], ...
    DECPROC: Gen($2E);                                                  // sub ... [esi], ...
  end;

  GenDWord(BaseTypeSize);                                               // ... BaseTypeSize
  end
else                                     // General rule
  begin
  case Size of
    1: begin
       GenNew($FE);                                                     // ... byte ptr ...
       end;
    2: begin
       GenNew($66); Gen($FF);                                           // ... word ptr ...
       end;
    4: begin
       GenNew($FF);                                                     // ... dword ptr ...
       end;
    end;

  case proc of
    INCPROC: Gen($06);                                                  // inc ... [esi]
    DECPROC: Gen($0E);                                                  // dec ... [esi]
    end;
  end;
end;

procedure GenerateRound(TruncMode: Boolean);
begin
GenPushToFPU;
Gen($DB);
if TruncMode then Gen($0C) else Gen($1C);
Gen($24);
end;

procedure GenerateDoubleFromInteger(Depth: Byte);
begin
Gen($DB); Gen($44); Gen($24); Gen(Depth);
Gen($DD); Gen($5C); Gen($24); Gen(Depth);
end;

procedure GenerateDoubleFromSingle;
begin
Gen($D9); Gen($04); Gen($24); GenPopFromFPU;
end;

procedure GenerateSingleFromDouble;
begin
GenPushToFPU; Gen($D9); Gen($1C); Gen($24);
end;
procedure GenerateMathFunction(func: TPredefProc; ResultType: Integer);
begin
if Types[ResultType].Kind = REALTYPE then       // Real type
  begin
  GenPushToFPU;                                                            // fld qword ptr [esp]  ;  st = operand
  case func of
    ABSFUNC:
      begin
      GenNew($D9); Gen($E1);                                               // fabs
      end;
    SQRFUNC:
      begin
      GenNew($DC); Gen($C8);                                               // fmul st, st
      end;
    SINFUNC:
      begin
      GenNew($D9); Gen($FE);                                               // fsin
      end;
    COSFUNC:
      begin
      GenNew($D9); Gen($FF);                                               // fcos
      end;
    ARCTANFUNC:
      begin
      GenNew($D9); Gen($E8);                                               // fld1
      GenNew($D9); Gen($F3);                                               // fpatan    ; st := arctan(x / 1.0)
      end;
    EXPFUNC:
      begin
      GenNew($D9); Gen($EA);                                               // fldl2e
      GenNew($DE); Gen($C9);                                               // fmul
      GenNew($D9); Gen($C0);                                               // fld st
      GenNew($D9); Gen($FC);                                               // frndint
      GenNew($DD); Gen($D2);                                               // fst st(2) ; st(2) := round(x * log2(e))
      GenNew($DE); Gen($E9);                                               // fsub
      GenNew($D9); Gen($F0);                                               // f2xm1     ; st := 2 ^ frac(x * log2(e)) - 1
      GenNew($D9); Gen($E8);                                               // fld1
      GenNew($DE); Gen($C1);                                               // fadd
      GenNew($D9); Gen($FD);                                               // fscale    ; st := 2 ^ frac(x * log2(e)) * 2 ^ round(x * log2(e)) = exp(x)
      end;
    LNFUNC:
      begin
      GenNew($D9); Gen($ED);                                               // fldln2
      GenNew($D9); Gen($C9);                                               // fxch
      GenNew($D9); Gen($F1);                                               // fyl2x     ; st := ln(2) * log2(x) = ln(x)
      end;
    SQRTFUNC:
      begin
      GenNew($D9); Gen($FA);                                               // fsqrt
      end;

  end;// case

  GenPopFromFPU;                                                           // fstp qword ptr [esp]  ;  [esp] := st;  pop
  end
else                                // Ordinal types
  case func of
    ABSFUNC:
      begin
      GenPopReg(EAX);                                                      // pop eax
      GenNew($83); Gen($F8); Gen($00);                                     // cmp eax, 0
      GenNew($7D); Gen($02);                                               // jge +2
      GenNew($F7); Gen($D8);                                               // neg eax
      GenPushReg(EAX);                                                     // push eax
      end;
    SQRFUNC:
      begin
      GenPopReg(EAX);                                                      // pop eax
      GenNew($F7); Gen($E8);                                               // imul eax
      GenPushReg(EAX);                                                     // push eax
      end;
  end;// case
end;// GenerateMathFunction

procedure GenerateUnaryOperator(op: TTokenKind; ResultType: Integer);
begin
if Types[ResultType].Kind = REALTYPE then     // Real type
  begin
  if op = MINUSTOK then
    begin
    GenPushToFPU;                                                          // fld qword ptr [esp]  ;  st = operand
    GenNew($D9); Gen($E0);                                                 // fchs
    GenPopFromFPU;                                                         // fstp qword ptr [esp] ;  [esp] := st;  pop
    end;
  end
else                                              // Ordinal types
  begin
  GenPopReg(EAX);                                                          // pop eax
  case op of
    MINUSTOK:
      begin
      GenNew($F7); Gen($D8);                                               // neg eax
      end;
    NOTTOK:
      begin
      GenNew($F7); Gen($D0);                                               // not eax
      end;
  end;// case

  if Types[ResultType].Kind = BOOLEANTYPE then
    begin
    GenNew($83); Gen($E0); Gen($01);                                       // and eax, 1
    end;

  GenPushReg(EAX);                                                         // push eax
  end;// else

end;

procedure GenerateByteOffset(Subtract, BaseOnLeft: Boolean);
begin
// Preserve an address held in a native slot while applying a signed
// 32-bit byte displacement. Pascal Integer variables remain four bytes.
if BaseOnLeft then
  begin
  GenPopReg(ECX);
  GenPopReg(EAX);
  end
else
  begin
  GenPopReg(EAX);
  GenPopReg(ECX);
  end;
Gen($48); Gen($63); Gen($C9);               // movsxd rcx, ecx
Gen($48);
if Subtract then Gen($2B) else Gen($03);   // sub/add rax, rcx
Gen($C1);
GenPushReg(EAX);
end;

procedure GenerateBinaryOperator(op: TTokenKind; ResultType: Integer);
begin
if Types[ResultType].Kind = REALTYPE then     // Real type
  begin
  GenPushToFPU;                                                            // fld qword ptr [esp]  ;  st = operand2
  DiscardStackTop(1);                                                      // add esp, 8
  GenPushToFPU;                                                            // fld qword ptr [esp]  ;  st(1) = operand2;  st = operand1

  case op of
    PLUSTOK:
      begin
      GenNew($DE); Gen($C1);                                               // fadd  ;  st(1) := st(1) + st;  pop
      end;
    MINUSTOK:
      begin
      GenNew($DE); Gen($E1);                                               // fsubr  ;  st(1) := st - st(1);  pop
      end;
    MULTOK:
      begin
      GenNew($DE); Gen($C9);                                               // fmul  ;  st(1) := st(1) * st;  pop
      end;
    DIVTOK:
      begin
      GenNew($DE); Gen($F1);                                               // fdivr  ;  st(1) := st / st(1);  pop
      end;
  end;// case

  GenPopFromFPU;                                                           // fstp dword ptr [esp]  ;  [esp] := st;  pop
  end // if
else                                          // Ordinal types
  begin
  // For commutative operators, use reverse operand order for better optimization
  if (op = PLUSTOK) or (op = ANDTOK) or (op = ORTOK) or (op = XORTOK) then
    begin
    GenPopReg(EAX);                                                        // pop eax
    GenPopReg(ECX);                                                        // pop ecx
    end
  else
    begin
    GenPopReg(ECX);                                                        // pop ecx
    GenPopReg(EAX);                                                        // pop eax
    end;

  case op of
    PLUSTOK:
      begin
      GenNew($03); Gen($C1);                                               // add eax, ecx
      end;
    MINUSTOK:
      begin
      GenNew($2B); Gen($C1);                                               // sub eax, ecx
      end;
    MULTOK:
      begin
      GenNew($F7); Gen($E9);                                               // imul ecx
      end;
    IDIVTOK, MODTOK:
      begin
      GenNew($99);                                                         // cdq
      GenNew($F7); Gen($F9);                                               // idiv ecx
      if op = MODTOK then
        begin
        GenNew($8B); Gen($C2);                                             // mov eax, edx         ; save remainder
        end;
      end;
    SHLTOK:
      begin
      GenNew($D3); Gen($E0);                                               // shl eax, cl
      end;
    SHRTOK:
      begin
      GenNew($D3); Gen($E8);                                               // shr eax, cl
      end;
    ANDTOK:
      begin
      GenNew($23); Gen($C1);                                               // and eax, ecx
      end;
    ORTOK:
      begin
      GenNew($0B); Gen($C1);                                               // or eax, ecx
      end;
    XORTOK:
      begin
      GenNew($33); Gen($C1);                                               // xor eax, ecx
      end;

  end;// case

  if Types[ResultType].Kind = BOOLEANTYPE then
    begin
    GenNew($83); Gen($E0); Gen($01);                                       // and eax, 1
    end;

  GenPushReg(EAX);                                                         // push eax
  end;// else
end;

procedure GenerateRelation(rel: TTokenKind; ValType: Integer);
begin
if Types[ValType].Kind = REALTYPE then        // Real type
  begin
  GenPushToFPU;                                                            // fld dword ptr [esp]  ;  st = operand2
  DiscardStackTop(1);                                                      // add esp, 8
  GenPushToFPU;                                                            // fld dword ptr [esp]  ;  st(1) = operand2;  st = operand1
  DiscardStackTop(1);                                                      // add esp, 8
  GenNew($DE); Gen($D9);                                                   // fcompp               ;  test st - st(1)
  GenNew($DF); Gen($E0);                                                   // fnstsw ax
  GenNew($9E);                                                             // sahf
  GenNew($B8); GenDWord(1);                                                // mov eax, 1           ;  TRUE

  case rel of
    EQTOK: GenNew($74);                                                    // je  ...
    NETOK: GenNew($75);                                                    // jne ...
    GTTOK: GenNew($77);                                                    // ja  ...
    GETOK: GenNew($73);                                                    // jae ...
    LTTOK: GenNew($72);                                                    // jb  ...
    LETOK: GenNew($76);                                                    // jbe ...
  end;// case
  end
else                                          // Ordinal types
  begin
  GenPopReg(ECX);                                                          // pop ecx
  GenPopReg(EAX);                                                          // pop eax
  if Types[ValType].Kind in [POINTERTYPE,PROCEDURALTYPE] then Gen($48);
    begin
    GenNew($39); Gen($C8);                                                 // cmp eax, ecx
    end;
  GenNew($B8); GenDWord(1);                                                // mov eax, 1           ;  TRUE

  case rel of
    EQTOK: GenNew($74);                                                    // je  ...
    NETOK: GenNew($75);                                                    // jne ...
    GTTOK: GenNew($7F);                                                    // jg  ...
    GETOK: GenNew($7D);                                                    // jge ...
    LTTOK: GenNew($7C);                                                    // jl  ...
    LETOK: GenNew($7E);                                                    // jle ...
  end;// case
  end;// else

Gen($02);                                                                  // ... +2
GenNew($31); Gen($C0);                                                     // xor eax, eax         ;  FALSE
GenPushReg(EAX);                                                           // push eax
end;

procedure GenerateAssignment(DesignatorType: Integer);
begin
Gen($58); Gen($5E);
case TypeSize(DesignatorType) of
  1: begin Gen($88); Gen($06) end;
  2: begin Gen($66); Gen($89); Gen($06) end;
  4: begin Gen($89); Gen($06) end;
  8: begin Gen($48); Gen($89); Gen($06) end;
else Error('Invalid store width')
end;
end;

procedure GenerateForAssignmentAndNumberOfIterations(CounterType: Integer; Down: Boolean);
begin
Gen($58); Gen($59); Gen($5E);
case TypeSize(CounterType) of
  1: begin Gen($88); Gen($0E) end;
  2: begin Gen($66); Gen($89); Gen($0E) end;
  4: begin Gen($89); Gen($0E) end;
else Error('Invalid counter width')
end;
if Down then begin Gen($29); Gen($C1); Gen($FF); Gen($C1); Gen($51) end
else begin Gen($29); Gen($C8); Gen($FF); Gen($C0); Gen($50) end;
end;
procedure GenerateStructuredAssignment(DesignatorType: Integer);
begin
// ECX should be preserved

GenPopReg(ESI);                                                            // pop esi      ; source address
GenPopReg(EDI);                                                            // pop edi      ; destination address

// Copy source to destination
GenPushReg(ECX);                                                           // push ecx
GenNew($B9); GenDWord(TypeSize(DesignatorType));                           // mov ecx, TypeSize(DesignatorType)
GenNew($FC);                                                               // cld          ; increment esi, edi after each step
GenNew($F3); Gen($A4);                                                     // rep movsb
GenPopReg(ECX);                                                            // pop ecx
end;

procedure GenerateInterfaceFieldAssignment(Offset: Integer; PopValueFromStack: Boolean; Value: LongInt; RelocType: TRelocType);
begin
if not PopValueFromStack then PushRelocConst(Value, RelocType);
Gen($5E); Gen($48); Gen($89); Gen($B5); GenDWord(Offset);
if PopValueFromStack then Gen($56);
end;

// Scalar SysV AMD64 layout. Both legacy C annotations select the native
// ABI. Stack slots are assigned in declaration order after each register
// class is exhausted. VAR parameters always carry an address.
type
  TLocation = record
    Floating: Boolean;
    Reg, StackOffset: Integer;
  end;
  TCallLayout = record
    Param: array[1..MAXPARAMS] of TLocation;
    StackBytes, NumXMM: Integer;
    FloatResult: Boolean;
  end;

procedure LayoutCall(const Signature: TSignature; var Layout: TCallLayout);
const
  IntegerRegs: array[1..6] of Integer = (7, 6, 2, 1, 8, 9);
var
  i, NumGPR: Integer;
  Arg: PParam;
begin
NumGPR := 0;
Layout.StackBytes := 0;
Layout.NumXMM := 0;
Layout.FloatResult := FALSE;
if Signature.ResultType <> 0 then
  begin
  if Types[Signature.ResultType].Kind in StructuredTypes then Error('Use VAR for aggregate C results');
  Layout.FloatResult := Types[Signature.ResultType].Kind in [REALTYPE, SINGLETYPE];
  end;
for i := 1 to Signature.NumParams do
  begin
  Arg := Signature.Param[i];
  if (Arg^.PassMethod = VALPASSING) and (Types[Arg^.DataType].Kind in StructuredTypes) then
    Error('Use VAR or CONST for aggregate C arguments');
  with Layout.Param[i] do
    begin
    Floating := (Arg^.PassMethod <> VARPASSING) and (Types[Arg^.DataType].Kind in [REALTYPE, SINGLETYPE]);
    Reg := -1;
    if Floating then
      begin
      if Layout.NumXMM < 8 then
        begin
        Reg := Layout.NumXMM;
        Inc(Layout.NumXMM);
        end;
      end
    else if NumGPR < 6 then
      begin
      Inc(NumGPR);
      Reg := IntegerRegs[NumGPR];
      end;
    if Reg < 0 then
      begin
      StackOffset := Layout.StackBytes;
      Layout.StackBytes := Layout.StackBytes + 8;
      end;
    end;
  end;
end;

procedure GenerateNativeCall(const Signature: TSignature; Target: Integer; Indirect: Boolean);
var
  Layout: TCallLayout;
  i, Source, Count: Integer;
begin
LayoutCall(Signature, Layout);
Count := Signature.NumParams;
// RBX is callee-saved. Keep the original operand stack above the
// 16-byte aligned outgoing area, including in nested expressions.
Gen($53);
Gen($48); Gen($89); Gen($E3);                       // mov rbx,rsp
Gen($48); Gen($83); Gen($E4); Gen($F0);             // and rsp,-16
if Layout.StackBytes > 0 then
  begin
  Gen($48); Gen($81); Gen($EC); GenDWord(Align(Layout.StackBytes, 16));
  end;
for i := 1 to Count do
  with Layout.Param[i] do
    begin
    Source := 8 * (Count - i + 1);
    if Reg < 0 then
      begin
      Gen($48); Gen($8B); Gen($83); GenDWord(Source); // mov rax,[rbx+source]
      Gen($48); Gen($89); Gen($84); Gen($24); GenDWord(StackOffset);
      end
    else if Floating then
      begin
      Gen($F3); Gen($0F); Gen($7E); Gen($83 + 8 * Reg); GenDWord(Source);
      end
    else
      begin
      if Reg >= 8 then Gen($4C) else Gen($48);
      Gen($8B); Gen($83 + 8 * (Reg and 7)); GenDWord(Source);
      end;
    end;
Gen($B8); GenDWord(Layout.NumXMM);
if Indirect then
  begin
  Gen($4C); Gen($8B); Gen($9B); GenDWord(8 * (Count + 1)); // mov r11,[rbx+target]
  Gen($41); Gen($FF); Gen($13);                             // call [r11]
  Inc(Count);
  end
else GenerateCall(Target, 1, 1);
Gen($48); Gen($89); Gen($DC);                       // mov rsp,rbx
Gen($5B);
if Count > 0 then DiscardStackTop(Count);
if Layout.FloatResult then
  begin
  Gen($66); Gen($48); Gen($0F); Gen($7E); Gen($C0); // movq rax,xmm0
  end;
end;

// An exported Pascal routine uses its usual frame internally. Translate
// its incoming SysV arguments before entering the Pascal body.
procedure GenerateNativeEntry(const Signature: TSignature);
var
  Layout: TCallLayout;
  i: Integer;
begin
LayoutCall(Signature, Layout);
Gen($53);
Gen($48); Gen($89); Gen($E3);                       // mov rbx,rsp
// Restore the program context even when native code has repurposed
// callee-saved registers. RBX still points at the original incoming slots.
for i := 4 to 7 do begin Gen($41); Gen($50 + i) end; // push r12..r15
GenerateCall(1034 - 2048, 1, 1);
for i := 1 to Signature.NumParams do
  with Layout.Param[i] do
    if Reg < 0 then
      begin
      Gen($FF); Gen($B3); GenDWord(16 + StackOffset); // push [rbx+16+offset]
      end
    else if Floating then
      begin
      Gen($66); Gen($48); Gen($0F); Gen($7E); Gen($C0 + 8 * Reg);
      Gen($50);
      end
    else
      begin
      if Reg >= 8 then Gen($41);
      Gen($50 + (Reg and 7));
      end;
Gen($E8); // call the body after the return sequence
if Layout.FloatResult then
  begin
  GenDWord(15);
  Gen($66); Gen($48); Gen($0F); Gen($6E); Gen($C0); // movq xmm0,rax
  end
else GenDWord(10);
for i := 7 downto 4 do begin Gen($41); Gen($58 + i) end; // pop r15..r12
Gen($5B);
Gen($C3);
end;

procedure GenerateImportFuncStub(EntryPoint: LongInt);
begin
Gen($E9); GenRelocDWord(EntryPoint - 2048, RELATIVERELOC);
end;
procedure GenerateCall(EntryPoint: LongInt; CallerNesting, CalleeNesting: Integer);
const
  StaticLinkAddr = 2 * 8;
var
  i: Integer;
begin
if (CallerNesting < 0) or (CalleeNesting < 1) or (CallerNesting - CalleeNesting < -1) then
  Error('Internal fault: Illegal nesting level');

if CalleeNesting > 1 then                        // If a nested routine is called, push static link as the last hidden parameter
  if CallerNesting - CalleeNesting = -1 then     // The caller and the callee's enclosing routine are at the same nesting level
    begin
    GenPushReg(EBP);                                                         // push ebp
    end
  else                                           // The caller is deeper
    begin
    Gen($48); GenNew($8B); Gen($75); Gen(StaticLinkAddr);                              // mov esi, [ebp + StaticLinkAddr]
    for i := 1 to CallerNesting - CalleeNesting do
      begin
      Gen($48); GenNew($8B); Gen($76); Gen(StaticLinkAddr);                            // mov esi, [esi + StaticLinkAddr]
      end;
    GenPushReg(ESI);                                                         // push esi
    end;

// Call the routine
GenNew($E8); GenRelocDWord(EntryPoint, RELATIVERELOC);
end;

procedure GenerateIndirectCall(CallAddressDepth: Integer);
begin
Gen($48); GenNew($8B); Gen($B4); Gen($24); GenDWord(CallAddressDepth);                 // mov esi, dword ptr [esp + CallAddressDepth]
GenNew($FF); Gen($16);                                                       // call [esi]
end;

procedure GenerateReturn(TotalParamsSize, Nesting: Integer);
begin
GenNew($C2);                                                                 // ret ...
if Nesting = 1 then
  GenWord(TotalParamsSize)                                                   // ... TotalParamsSize
else
  GenWord(TotalParamsSize + 8);                                              // ... TotalParamsSize + 8   ; + 4 is for static link
end;

procedure GenerateForwardReference;
begin
GenNew($90);                                                     // nop   ; jump to the procedure entry point will be inserted here
GenNew($90);                                                     // nop
GenNew($90);                                                     // nop
GenNew($90);                                                     // nop
GenNew($90);                                                     // nop
end;

procedure GenerateForwardResolution(CodePos: Integer; RoutineJump: Boolean = FALSE);
begin
GenAt(CodePos, $E9);
if RoutineJump then AddReloc(CodePos + 1, GetCodeSize, RELATIVERELOC)
else GenDWordAt(CodePos + 1, GetCodeSize - (CodePos + 5));
end;

procedure GenerateForwardResolutionToDestination(CodePos, DestPos: Integer);
begin
GenAt(CodePos, $E9); GenDWordAt(CodePos + 1, DestPos - (CodePos + 5));          // jmp DestPos
end;

procedure GenerateIfCondition;
begin
Gen($58); Gen($85); Gen($C0); Gen($75); Gen(5);
end;
procedure GenerateIfProlog;
begin
SaveCodePos;

GenNew($90);                                                   // nop   ; jump to the IF block end will be inserted here
GenNew($90);                                                   // nop
GenNew($90);                                                   // nop
GenNew($90);                                                   // nop
GenNew($90);                                                   // nop
end;

procedure GenerateElseProlog;
var
  CodePos: Integer;
begin
CodePos := RestoreCodePos;
GenAt(CodePos, $E9); GenDWordAt(CodePos + 1, GetCodeSize - (CodePos + 5) + 5);  // jmp (IF..THEN block end)

GenerateIfProlog;
end;

procedure GenerateIfElseEpilog;
var
  CodePos: Integer;
begin
CodePos := RestoreCodePos;
GenAt(CodePos, $E9); GenDWordAt(CodePos + 1, GetCodeSize - (CodePos + 5));      // jmp (IF..THEN block end)
end;

procedure GenerateCaseProlog;
begin
GenPopReg(ECX);                                                 // pop ecx           ; CASE switch value
GenNew($B0); Gen($00);                                          // mov al, 00h       ; initial flag mask
end;

procedure GenerateCaseEpilog(NumCaseStatements: Integer);
var
  i: Integer;
begin
for i := 1 to NumCaseStatements do
  GenerateIfElseEpilog;
end;

procedure GenerateCaseEqualityCheck(Value: LongInt);
begin
GenNew($81); Gen($F9); GenDWord(Value);                        // cmp ecx, Value
GenNew($9F);                                                   // lahf
GenNew($0A); Gen($C4);                                         // or al, ah
end;

procedure GenerateCaseRangeCheck(Value1, Value2: LongInt);
begin
GenNew($81); Gen($F9); GenDWord(Value1);                       // cmp ecx, Value1
GenNew($7C); Gen($0A);                                         // jl +10
GenNew($81); Gen($F9); GenDWord(Value2);                       // cmp ecx, Value2
GenNew($7F); Gen($02);                                         // jg +2
GenNew($0C); Gen($40);                                         // or al, 40h     ; set zero flag on success
end;

procedure GenerateCaseStatementProlog;
begin
GenNew($24); Gen($40);                                         // and al, 40h    ; test zero flag
GenNew($75); Gen($05);                                         // jnz +5         ; if set, jump to the case statement
GenerateIfProlog;
end;

procedure GenerateCaseStatementEpilog;
var
  StoredCodeSize: LongInt;
begin
StoredCodeSize := GetCodeSize;

GenNew($90);                                                   // nop   ; jump to the CASE block end will be inserted here
GenNew($90);                                                   // nop
GenNew($90);                                                   // nop
GenNew($90);                                                   // nop
GenNew($90);                                                   // nop

GenerateIfElseEpilog;

Inc(CodePosStackTop);
CodePosStack[CodePosStackTop] := StoredCodeSize;
end;

procedure GenerateWhileCondition;
begin
GenerateIfCondition;
end;

procedure GenerateWhileProlog;
begin
GenerateIfProlog;
end;

procedure GenerateWhileEpilog;
var
  CodePos, CurPos, ReturnPos: Integer;
begin
CodePos := RestoreCodePos;
GenAt(CodePos, $E9); GenDWordAt(CodePos + 1, GetCodeSize - (CodePos + 5) + 5);  // jmp (WHILE..DO block end)

ReturnPos := RestoreCodePos;
CurPos := GetCodeSize;
GenNew($E9); GenDWord(ReturnPos - (CurPos + 5));                                   // jmp ReturnPos
end;

procedure GenerateRepeatCondition;
begin
GenerateIfCondition;
end;

procedure GenerateRepeatProlog;
begin
SaveCodePos;
end;

procedure GenerateRepeatEpilog;
var
  CurPos, ReturnPos: Integer;
begin
ReturnPos := RestoreCodePos;
CurPos := GetCodeSize;
GenNew($E9); GenDWord(ReturnPos - (CurPos + 5));               // jmp ReturnPos
end;

procedure GenerateForCondition;
begin
// Check remaining number of iterations
GenNew($83); Gen($3C); Gen($24); Gen($00);                           // cmp dword ptr [esp], 0
GenNew($7F); Gen($05);                                               // jg +5
end;

procedure GenerateForProlog;
begin
Inc(ForLoopNesting);
GenerateIfProlog;
end;

procedure GenerateForEpilog(CounterType: Integer; Down: Boolean);
begin
// Increment/decrement counter variable
if Down then
  GenerateIncDec(DECPROC, TypeSize(CounterType))
else
  GenerateIncDec(INCPROC, TypeSize(CounterType));

// Decrement remaining number of iterations
GenNew($FF); Gen($0C); Gen($24);                                     // dec dword ptr [esp]

GenerateWhileEpilog;

Dec(ForLoopNesting);
end;

procedure GenerateGotoProlog;
begin
NumGotos := 0;
end;

procedure GenerateGoto(LabelIndex: Integer);
begin
Inc(NumGotos);
Gotos[NumGotos].Pos := GetCodeSize;
Gotos[NumGotos].LabelIndex := LabelIndex;
Gotos[NumGotos].ForLoopNesting := ForLoopNesting;

GenNew($90);               // nop   ; the remaining numbers of iterations of all nested FOR loops will be removed from stack here
GenNew($90);               // nop
GenNew($90);               // nop
GenNew($90);               // nop
GenNew($90);               // nop
GenNew($90);               // nop

Gen($90); GenerateForwardReference;
end;

procedure GenerateGotoEpilog;
var
  CodePos: LongInt;
  i: Integer;
begin
for i := 1 to NumGotos do
  begin
  CodePos := Gotos[i].Pos;
  DiscardStackTopAt(CodePos, Gotos[i].ForLoopNesting - Ident[Gotos[i].LabelIndex].ForLoopNesting); // Remove the remaining numbers of iterations of all nested FOR loops
  GenerateForwardResolutionToDestination(CodePos + 7, Ident[Gotos[i].LabelIndex].Address);
  end;
end;

procedure GenerateShortCircuitProlog(op: TTokenKind);
begin
GenPopReg(EAX);                                                    // pop eax
GenNew($85); Gen($C0);                                             // test eax, eax
case op of
  ANDTOK: GenNew($75);                                             // jne ...
  ORTOK:  GenNew($74);                                             // je  ...
end;
Gen($05);                                                          // ... +5

GenerateIfProlog;
end;

procedure GenerateShortCircuitEpilog;
begin
GenPopReg(EAX);                                                    // pop eax
GenerateIfElseEpilog;
GenPushReg(EAX);                                                   // push eax
end;

procedure GenerateNestedProcsProlog;
begin
GenerateIfProlog;
end;

procedure GenerateNestedProcsEpilog;
begin
GenerateIfElseEpilog;
end;

procedure GenerateFPUInit;
begin
GenNew($DB); Gen($E3);                                           // fninit
end;

procedure GenerateStackFrameProlog(PreserveRegs: Boolean);
begin
Gen($55); Gen($48); Gen($89); Gen($E5);
Gen($48); Gen($81); Gen($EC);
SaveCodePos; GenDWord(0);
end;

procedure GenerateStackFrameEpilog(TotalStackStorageSize: LongInt; PreserveRegs: Boolean);
begin
GenDWordAt(RestoreCodePos,TotalStackStorageSize);
Gen($C9);
end;
procedure GenerateBreakProlog(LoopNesting: Integer);
begin
BreakCall[LoopNesting].NumCalls := 0;
end;

procedure GenerateBreakCall(LoopNesting: Integer);
begin
Inc(BreakCall[LoopNesting].NumCalls);
BreakCall[LoopNesting].Pos[BreakCall[LoopNesting].NumCalls] := GetCodeSize;

GenerateForwardReference;
end;

procedure GenerateBreakEpilog(LoopNesting: Integer);
var
  i: Integer;
begin
for i := 1 to BreakCall[LoopNesting].NumCalls do
  GenerateForwardResolution(BreakCall[LoopNesting].Pos[i]);
end;

procedure GenerateContinueProlog(LoopNesting: Integer);
begin
ContinueCall[LoopNesting].NumCalls := 0;
end;

procedure GenerateContinueCall(LoopNesting: Integer);
begin
Inc(ContinueCall[LoopNesting].NumCalls);
ContinueCall[LoopNesting].Pos[ContinueCall[LoopNesting].NumCalls] := GetCodeSize;

GenerateForwardReference;
end;

procedure GenerateContinueEpilog(LoopNesting: Integer);
var
  i: Integer;
begin
for i := 1 to ContinueCall[LoopNesting].NumCalls do
  GenerateForwardResolution(ContinueCall[LoopNesting].Pos[i]);
end;

procedure GenerateExitProlog;
begin
ExitCall.NumCalls := 0;
end;

procedure GenerateExitCall;
begin
DiscardStackTop(ForLoopNesting);      // Remove the remaining numbers of iterations of all nested FOR loops

Inc(ExitCall.NumCalls);
ExitCall.Pos[ExitCall.NumCalls] := GetCodeSize;

GenerateForwardReference;
end;

procedure GenerateExitEpilog;
var
  i: Integer;
begin
for i := 1 to ExitCall.NumCalls do
  GenerateForwardResolution(ExitCall.Pos[i]);
end;

end.
