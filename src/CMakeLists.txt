add_library(mainlib STATIC 
        networking/tcp_server.cpp
        networking/tcp_client.cpp
        iso8583/message_parser.cpp
        iso8583/field_reader.cpp
        iso8583/field_definition.cpp
        transaction/transaction.cpp
        transaction/transaction_validator.cpp
        transaction/transaction_manager.cpp
        transaction/transaction_processor.cpp
        routing/router.cpp
        processing/response_handler.cpp
    )


target_include_directories(mainlib PUBLIC ../include)