// Adapted from KolibriOS programs/develop/fp/examples/src/example.pp.
// UTF-8 window titles and text are accepted directly by KolibriOS64.
program Example;

uses KolibriOS;

procedure DoPaint;
begin
  BeginDraw;
  // Allow space for the 16-letter caption and three 24-pixel title buttons.
  DrawWindow(200, 200, 216, 50, 'ПРИМЕР ПРОГРАММЫ', $AABBCC,
             WS_SKINNED_SIZABLE + WS_CLIENT_COORDS + WS_CAPTION, CAPTION_MOVABLE);
  DrawText(3, 8, 'Нажмите любую клавишу...', 0, 0, DT_UTF8_8x16 or DT_ZSTRING, 0);
  EndDraw
end;

procedure DoKey;
var
  Key: TKeyboardInput;
  Note: Integer;
begin
  Key := GetKey;
  Note := Ord(Key.Code);
  // In the original 55.55 stream, $90 encodes $90 - $81 ticks.
  // The high nibble of the character is the octave, the low one the note.
  if (Note <= $8C) and ((Note and 15) in [1..12]) then
    K64Call(13, 42, Note, $90 - $81, 0)
end;

function DoButton: Boolean;
begin
  Result := GetButton.ID <> 1
end;

function ProcessMessage: Boolean;
begin
  Result := True;
  case WaitEvent of
    REDRAW_EVENT: DoPaint;
    KEY_EVENT: DoKey;
    BUTTON_EVENT: Result := DoButton
  end
end;

begin
  SetEventMask(EM_REDRAW or EM_KEY or EM_BUTTON);
  while ProcessMessage do
    begin end
end.
