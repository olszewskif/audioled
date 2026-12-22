cmake_minimum_required(VERSION 4.4)
project(audio_loopback)

set(CMAKE_CXX_STANDARD 20)

find_package(sdbus-c++ REQUIRED)
find_package(CURL REQUIRED)
find_package(OpenSSL REQUIRED)

add_executable(audio_loopback src/main.cpp
        src/miniaudio.h
        src/Application.cpp
        src/Application.hpp
        src/AudioCapture.cpp
        src/AudioCapture.hpp
        src/network/SocketClient.cpp
        src/network/SocketClient.hpp
        src/Band.cpp
        src/Band.hpp
        src/IMediaMonitor.hpp
        src/DesktopSpotifyMonitor.cpp
        src/DesktopSpotifyMonitor.hpp
        src/network/HttpClient.cpp
        src/network/HttpClient.hpp
        src/ColorExtractor.cpp
        src/ColorExtractor.hpp
        src/Image.cpp
        src/Image.hpp
        src/httplib.h
        src/network/HttpServer.cpp
        src/network/HttpServer.hpp
        src/network/ApiController.cpp
        src/network/ApiController.hpp
        src/json.hpp
        src/ConfigService.cpp
        src/ConfigService.hpp
        src/Context.hpp)

target_include_directories(audio_loopback PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/../shared)

target_link_libraries(audio_loopback PRIVATE SDBusCpp::sdbus-c++)
target_link_libraries(audio_loopback PRIVATE CURL::libcurl)
target_link_libraries(audio_loopback PRIVATE OpenSSL::SSL OpenSSL::Crypto)
