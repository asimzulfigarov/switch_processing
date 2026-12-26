add_subdirectory(src) 

add_executable(merchant_simulator  main.cpp)
target_link_libraries(merchant_simulator  PRIVATE merchantsimlib)