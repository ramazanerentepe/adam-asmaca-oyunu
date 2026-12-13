cmake_minimum_required(VERSION 3.16)

project(AdamAsmacaOyunu VERSION 1.0 LANGUAGES CXX)

set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets Sql)

# kelimeler.db dosyasının aranacağı klasör. Varsayılan: proje klasörü.
# Dağıtım derlemesinde -DVERITABANI_DIZINI=. verilir (exe'nin yanındaki dosya).
set(VERITABANI_DIZINI "${CMAKE_CURRENT_SOURCE_DIR}" CACHE STRING "kelimeler.db dosyasının klasörü")

set(PROJECT_SOURCES
        main.cpp
        mainwindow.cpp
        mainwindow.h
        mainwindow.ui
        kelimepaneli.cpp
        kelimepaneli.h
        oyunpaneli.cpp
        oyunpaneli.h
        adamcizimi.cpp
        adamcizimi.h
        veritabani.cpp
        veritabani.h
)

qt_add_executable(AdamAsmacaOyunu
    MANUAL_FINALIZATION
    ${PROJECT_SOURCES}
    images/resimler.qrc
)

target_link_libraries(AdamAsmacaOyunu PRIVATE Qt6::Widgets Qt6::Sql)

target_compile_definitions(AdamAsmacaOyunu PRIVATE
    PROJE_DIZINI="${VERITABANI_DIZINI}"
)

set_target_properties(AdamAsmacaOyunu PROPERTIES
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
)

include(GNUInstallDirs)
install(TARGETS AdamAsmacaOyunu
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

qt_finalize_executable(AdamAsmacaOyunu)
