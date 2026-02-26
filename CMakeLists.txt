cmake_minimum_required(VERSION 3.16)
project(ClaimsManager)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Включаем автоматическую генерацию
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)   # ← Генерирует ui_*.h из .ui
set(CMAKE_AUTORCC ON)

# Укажите путь к Qt (настройте под свой путь!)
set(CMAKE_PREFIX_PATH "C:/Qt/6.10.2/mingw_64")

find_package(Qt6 REQUIRED COMPONENTS Core Widgets Sql)

# Источники
set(SOURCES
    src/main.cpp
    src/mainwindow.cpp
    src/database.cpp
    src/claim.cpp
    src/document.cpp
    src/contractor.cpp
    src/template.cpp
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
    src/docxreplacer.h
    src/settings.h
    src/settingsdialog.h
)

# Только .ui файлы (не .h!) — CMake сам найдёт и обработает
set(FORMS
    ${CMAKE_CURRENT_SOURCE_DIR}/ui/mainwindow.ui
    ${CMAKE_CURRENT_SOURCE_DIR}/ui/settingsdialog.ui
)

# Создаём приложение
add_executable(ClaimsManager ${SOURCES} ${HEADERS} ${FORMS})

# Подключаем библиотеки
target_link_libraries(ClaimsManager PRIVATE Qt6::Core Qt6::Widgets Qt6::Sql)

# Для MinGW
if(MINGW)
    target_link_libraries(ClaimsManager PRIVATE -lwinmm -lws2_32)
endif()

# Без консоли
set_target_properties(ClaimsManager PROPERTIES WIN32_EXECUTABLE TRUE)