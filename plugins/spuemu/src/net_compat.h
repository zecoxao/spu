// Cross-platform socket compatibility shim for the SPU emulator GDB RSP server.
//
// Presents a tiny Winsock-flavoured surface (SOCKET / INVALID_SOCKET /
// SOCKET_ERROR / closesocket) on top of BSD sockets so the GDB server code
// compiles and runs identically on Windows, Linux, and macOS. Socket handles
// are stored as intptr_t by callers; this header supplies the platform types,
// the system headers, and one-shot socket-library init/teardown.
#ifndef SPU_NET_COMPAT_H
#define SPU_NET_COMPAT_H

#ifdef _WIN32
#  ifndef WIN32_LEAN_AND_MEAN
#    define WIN32_LEAN_AND_MEAN
#  endif
#  include <winsock2.h>
#  include <ws2tcpip.h>
using socklen_t = int;
#else
#  include <arpa/inet.h>
#  include <netinet/in.h>
#  include <sys/socket.h>
#  include <unistd.h>

// Winsock names mapped onto their BSD-socket equivalents.
using SOCKET = int;
#  ifndef INVALID_SOCKET
#    define INVALID_SOCKET (-1)
#  endif
#  ifndef SOCKET_ERROR
#    define SOCKET_ERROR (-1)
#  endif
inline int closesocket(SOCKET fd) { return ::close(fd); }
#endif

namespace spu {

// Initialise the platform socket library (WSAStartup on Windows, no-op on
// POSIX). Returns true on success; safe to call once per GdbServer.
inline bool NetInit() {
#ifdef _WIN32
    WSADATA wsa{};
    return WSAStartup(MAKEWORD(2, 2), &wsa) == 0;
#else
    return true;
#endif
}

// Tear down the platform socket library (WSACleanup on Windows, no-op on POSIX).
inline void NetShutdown() {
#ifdef _WIN32
    WSACleanup();
#endif
}

}  // namespace spu

#endif  // SPU_NET_COMPAT_H
