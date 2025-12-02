find_package(Boost 1.72 REQUIRED)

add_executable(gameserver)
target_sources(gameserver
    PRIVATE
        gameserver.cpp
)

target_link_libraries(gameserver
    PRIVATE
        networking
        Boost::boost
)

add_dependencies(gameserver webClient)

add_executable(testclient)
target_sources(testclient
    PRIVATE 
        testclient.cpp
)

target_include_directories(testclient
    PRIVATE
        ${Boost_INCLUDE_DIR}
)

target_link_libraries(testclient
    PRIVATE
        ${Boost_LIBRARIES}
        ${CMAKE_THREAD_LIBS_INIT}
)
