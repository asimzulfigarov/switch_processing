add_executable(idempotency_test idempotency_manager_test.cpp)


target_link_libraries(idempotency_test PRIVATE mainlib GTest::gtest_main) 