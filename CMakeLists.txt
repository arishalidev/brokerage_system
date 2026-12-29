cmake_minimum_required(VERSION 3.25)
project(online_brokerage LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(BrokerageSystem src/BrokerageSystem.cpp src/Account.cpp src/User.cpp src/Order.cpp)
target_include_directories(BrokerageSystem PUBLIC include)

add_executable(app src/main.cpp)
target_link_libraries(app PRIVATE BrokerageSystem)

enable_testing()
add_subdirectory(tests)
