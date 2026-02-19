cmake_minimum_required(VERSION 3.16)
project(ClaimsManager)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 🔥 ВАЖНО: включаем автоматическую обработку UI файлов
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)   # ← Генерирует ui_*.h из .ui
set(CMAKE_AUTORCC ON)

# Путь к Qt (настройте под себя)
set(CMAKE_PREFIX_PATH "C:/Qt/6.10.2/mingw_64")

find_package(Qt6 REQUIRED COMPONENTS Core Widgets Sql)

# Исходные файлы
set(SOURCES
    src/main.cpp
    src/mainwindow.cpp
    src/database.cpp
    src/claim.cpp
    src/document.cpp
    src/contractor.cpp
    src/template.cpp
    src/docxgenerator.cpp
    src/docxreplacer.cpp
    src/settings.cpp
    src/settingsdialog.cpp
)

set(HEADERS
    src/mainwindow.h
    src/database.h
    src/claim.h
    src/document.h
    src/contractor.h
    src/template.h
    src/docxgenerator.h
    src/docxreplacer.h
    src/settings.h
    src/settingsdialog.h
)

# 🔥 Добавляем .ui файлы — без этого ui_settingsdialog.h не генерируется!
set(FORMS
    ui/mainwindow.ui
    ui/settingsdialog.ui
)

# Создаём приложение
add_executable(ClaimsManager ${SOURCES} ${HEADERS} ${FORMS})

# Подключаем библиотеки
target_link_libraries(ClaimsManager PRIVATE Qt6::Core Qt6::Widgets Qt6::Sql)

# Для MinGW
if(MINGW)
    target_link_libraries(ClaimsManager PRIVATE -lwinmm -lws2_32)
endif()

# Без консоли (окно без черного терминала)
set_target_properties(ClaimsManager PROPERTIES WIN32_EXECUTABLE TRUE)