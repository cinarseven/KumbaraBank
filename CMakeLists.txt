cmake_minimum_required(VERSION 3.20)
project(KumbaraBank CXX)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(cekirdek
    src/para.cpp src/tarih.cpp src/islem.cpp src/hesap.cpp src/vadesiz_hesap.cpp
    src/vadeli_hesap.cpp src/kredi_karti_hesabi.cpp src/musteri.cpp src/banka.cpp)
target_include_directories(cekirdek PUBLIC include)
if(MSVC)
  target_compile_options(cekirdek PUBLIC /W4 /utf-8)
else()
  target_compile_options(cekirdek PUBLIC -Wall -Wextra)
endif()

add_executable(uygulama src/main.cpp)
target_link_libraries(uygulama PRIVATE cekirdek)

enable_testing()
add_executable(testler tests/testler.cpp)
target_link_libraries(testler PRIVATE cekirdek)
if(MSVC)
  target_compile_options(testler PRIVATE /UNDEBUG)
else()
  target_compile_options(testler PRIVATE -UNDEBUG)
endif()
add_test(NAME tum_testler COMMAND testler)
