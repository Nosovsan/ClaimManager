#include "mainwindow.h"
#include <QApplication>
#include <QDir>
#include <QDebug>
#include <QLibraryInfo>
#include <QSqlDatabase>  // ← Добавить эту строку

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    // Устанавливаем пути к плагинам
    QString appDir = QApplication::applicationDirPath();

    // Добавляем все возможные пути
    QStringList paths;
    paths << appDir
          << appDir + "/plugins"
          << appDir + "/../plugins"
          << QLibraryInfo::path(QLibraryInfo::PluginsPath);

    for (const QString &path : paths) {
        QCoreApplication::addLibraryPath(path);
    }

    // Отладочная информация
    qDebug() << "=== Application Info ===";
    qDebug() << "App dir:" << appDir;
    qDebug() << "Library paths:" << QCoreApplication::libraryPaths();

    // Проверяем наличие SQLite драйвера
    qDebug() << "Available SQL drivers:" << QSqlDatabase::drivers();

    app.setApplicationName("Claims Manager");
    app.setOrganizationName("YourCompany");

    MainWindow window;
    window.show();

    return app.exec();
}