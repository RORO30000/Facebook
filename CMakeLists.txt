cmake_minimum_required(VERSION 3.10)
project(SocialNetworkBackend CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_compile_options(-Wall -Wextra -O3)

include_directories(include)

add_executable(social_network
    src/SocialNetworkBackend.cpp
    main.cpp
)
