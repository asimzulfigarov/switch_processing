add_library(mainlib STATIC 
        networking/tcp_server.cpp
        networking/tcp_client.cpp
        networking/connection_manager.cpp
        iso8583/message_parser.cpp
        iso8583/field_reader.cpp
        iso8583/field_definition.cpp
        transaction/transaction.cpp
        transaction/transaction_validator.cpp
        transaction/transaction_manager.cpp
        transaction/transaction_processor.cpp
        transaction/idempotency_manager.cpp
        routing/router.cpp
        processing/response_handler.cpp
        database/transaction_repository.cpp
        concurrency/task_queue.cpp
        concurrency/thread_pool.cpp
    )


target_include_directories(mainlib PUBLIC ../include)

target_link_libraries(mainlib PUBLIC config)


find_package(PkgConfig REQUIRED)
pkg_check_modules(PQXX REQUIRED IMPORTED_TARGET libpqxx)
target_link_libraries(mainlib PUBLIC PkgConfig::PQXX)