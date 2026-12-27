// XD Pascal, Vasiliy Tereshkov, BSD-2-Clause. Native KolibriOS64 binding.
unit Network;

interface

uses
  KolibriOS, Libs;

const
// Socket types
  SOCK_STREAM    = 1;
  SOCK_DGRAM     = 2;
  SOCK_RAW       = 3;

// IP protocols
  IPPROTO_IP     = 0;
  IPPROTO_ICMP   = 1;
  IPPROTO_TCP    = 6;
  IPPROTO_UDP    = 17;
  IPPROTO_RAW    = 255;

// IP options
  IP_TTL         = 2;

// Address families
  AF_UNSPEC      = 0;
  AF_LOCAL       = 1;
  AF_INET4       = 2;  // IPv4
  AF_INET6       = 10; // IPv6

  PF_UNSPEC      = AF_UNSPEC;
  PF_LOCAL       = AF_LOCAL;
  PF_INET4       = AF_INET4;
  PF_INET6       = AF_INET6;

// Flags for addrinfo
  AI_PASSIVE     = 1;
  AI_CANONNAME   = 2;
  AI_NUMERICHOST = 4;
  AI_NUMERICSERV = 8;
  AI_ADDRCONFIG  = $0400;

type
  PSockAddr = ^TSockAddr;
  TSockAddr = packed record
    sin_family: Word;                // sa_family_t
    sin_port:   Word;                // in_port_t
    sin_addr:   Integer;             // struct in_addr
    sin_zero:   array[0..7] of Byte; // zero
  end;

  PAddrInfo = ^TAddrInfo;
  TAddrInfo = packed record
    ai_flags:     Integer;  // bitmask of AI_*
    ai_family:    Integer;  // PF_*
    ai_socktype:  Integer;  // SOCK_*
    ai_protocol:  Integer;  // 0 or IPPROTO_*
    ai_addrlen:   Integer;  // length of ai_addr
    Padding:      Integer;  // LP64 alignment
    ai_canonname: PAnsiChar; // char*
    ai_addr:      PSockAddr; // struct sockaddr*
    ai_next:      PAddrInfo; // struct addrinfo*
  end;

  // NETWORK.K64 retains this request at the same address until abort or completion.
  TNativeRequest = packed record
    Deadline: TK64Reg;
    Server, QueryLength, Flags, SockType, Service, Active: Integer;
    Name: array[0..253] of Char;
    Query: array[0..271] of Byte;
    Padding: Word;
  end;

  PReqData = ^TReqData;
  TReqData = packed record
    socketnum: Integer;
    // external code should not look on rest of this structure,
    // it is internal for getaddrinfo_start/process/abort
    reqid:     Word; // DNS request ID
    socktype:  Byte; // SOCK_* or 0 for any
    reserved1: Byte;
    service:   Integer;
    flags:     Integer;
    reserved:  array[0..15] of Byte;
    Request:   TNativeRequest;
  end;

var
  inet_ntoa: function(Address: Integer): PAnsiChar stdcall;
  inet_addr: function(cp: PAnsiChar): Integer stdcall;
  getaddrinfo: function(HostName, ServName: PAnsiChar; Hints: PAddrInfo; var Res: PAddrInfo): Integer stdcall;
  freeaddrinfo: procedure(AddrInfo: PAddrInfo) stdcall;
  getaddrinfo_start: function(HostName, ServName: PAnsiChar; Hints: PAddrInfo; var Res: PAddrInfo; var ReqData: TReqData): Integer stdcall;
  getaddrinfo_process: function(var ReqData: TReqData; var Res: PAddrInfo): Integer stdcall;
  getaddrinfo_abort: procedure(var ReqData: TReqData) stdcall;

procedure Network_initialization;

implementation

var
  NativeStart: function(Host, Service: PAnsiChar; Hints: PAddrInfo;
    var Res: PAddrInfo; var Request: TNativeRequest): Integer stdcall;
  NativeProcess: function(var Request: TNativeRequest; var Res: PAddrInfo): Integer stdcall;
  NativeAbort: procedure(var Request: TNativeRequest) stdcall;

function StartLookup(Host, Service: PAnsiChar; Hints: PAddrInfo;
    var Res: PAddrInfo; var Data: TReqData): Integer stdcall;
begin
  FillChar(Data, SizeOf(Data), #0);
  Result := NativeStart(Host, Service, Hints, Res, Data.Request);
  Data.socketnum := Data.Request.Active;
  Data.reqid := Data.Request.Query[0] shl 8 or Data.Request.Query[1];
  Data.socktype := Data.Request.SockType;
  Data.service := Data.Request.Service;
  Data.flags := Data.Request.Flags;
end;

function ProcessLookup(var Data: TReqData; var Res: PAddrInfo): Integer stdcall;
begin
  Result := NativeProcess(Data.Request, Res);
  Data.socketnum := Data.Request.Active;
end;

procedure AbortLookup(var Data: TReqData) stdcall;
begin
  NativeAbort(Data.Request);
  Data.socketnum := Data.Request.Active;
end;

procedure Network_initialization;
var Module: Pointer;
begin
  Module := LoadLibrary('/LIB/NETWORK.K64');
  InitLibrary(RequireExport(Module, 'lib_init'));
  inet_ntoa := RequireExport(Module, 'inet_ntoa');
  inet_addr := RequireExport(Module, 'inet_addr');
  getaddrinfo := RequireExport(Module, 'getaddrinfo');
  freeaddrinfo := RequireExport(Module, 'freeaddrinfo');
  NativeStart := RequireExport(Module, 'getaddrinfo_start');
  NativeProcess := RequireExport(Module, 'getaddrinfo_process');
  NativeAbort := RequireExport(Module, 'getaddrinfo_abort');
  getaddrinfo_start := @StartLookup;
  getaddrinfo_process := @ProcessLookup;
  getaddrinfo_abort := @AbortLookup;
end;

end.
