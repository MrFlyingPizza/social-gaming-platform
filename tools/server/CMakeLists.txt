add_executable(gameserver)
target_sources(gameserver
    PRIVATE
        gameserver.cpp
)

add_executable(testclient)
target_sources(testclient
    PRIVATE 
        testclient.cpp
)

target_link_libraries(gameserver
    PRIVATE
        networking
)