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
        src/audio/MiniAudioCapture.cpp
        src/audio/MiniAudioCapture.hpp
        src/network/UdpSocketClient.cpp
        src/network/UdpSocketClient.hpp
        src/audio/Band.cpp
        src/audio/Band.hpp
        src/media/IMediaMonitor.hpp
        src/media/DesktopSpotifyMonitor.cpp
        src/media/DesktopSpotifyMonitor.hpp
        src/network/HttpClient.cpp
        src/network/HttpClient.hpp
        src/media/MedianCutExtractor.cpp
        src/media/MedianCutExtractor.hpp
        src/media/Image.cpp
        src/media/Image.hpp
        src/httplib.h
        src/network/HttpServer.cpp
        src/network/HttpServer.hpp
        src/network/ApiController.cpp
        src/network/ApiController.hpp
        src/json.hpp
        src/led/LedManager.cpp
        src/led/LedManager.hpp
        src/led/ILedController.hpp
        src/led/UdpLedController.cpp
        src/led/UdpLedController.hpp
        src/led/VirtualLedController.hpp
        src/led/VirtualLedController.cpp
        src/model/Model.hpp
        src/audio/AudioManager.cpp
        src/audio/AudioManager.hpp
        src/audio/AudioManager.hpp
        src/audio/AudioManager.hpp
        src/audio/IAudioCapture.hpp
        src/Algorithms.cpp
        src/Algorithms.hpp
        src/media/MediaManager.cpp
        src/media/MediaManager.hpp
        src/media/IColorExtractor.hpp
)

target_include_directories(audio_loopback PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/../shared)

target_link_libraries(audio_loopback PRIVATE SDBusCpp::sdbus-c++)
target_link_libraries(audio_loopback PRIVATE CURL::libcurl)
target_link_libraries(audio_loopback PRIVATE OpenSSL::SSL OpenSSL::Crypto)
