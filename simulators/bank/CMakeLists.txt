add_subdirectory(src) 

add_executable(bank_simulator  main.cpp)
target_link_libraries(bank_simulator  PRIVATE banksimlib mainlib)