add_library(mainlib STATIC networking/tcp_server.cpp)


target_include_directories(mainlib PUBLIC ../include)