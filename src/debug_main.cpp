#include <QCoreApplication>
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>
#include <QDir>
#include <QDebug>
#include <QFile>
#include <QLibrary>
#include <QLibraryInfo>

int main(int argc, char *argv[])
{
    QCoreApplication app(argc, argv);
    
    qDebug() << "\n=== DEBUG START ===";
    qDebug() << "Current directory:" << QDir::currentPath();
    qDebug() << "Application path:" << QCoreApplication::applicationDirPath();
    
    // 1. Проверяем права на запись
    qDebug() << "\n1. Testing write permissions...";
    QString testFile = QDir::currentPath() + "/test_write.tmp";
    QFile file(testFile);
    if (file.open(QIODevice::WriteOnly)) {
        file.write("test");
        file.close();
        file.remove();
        qDebug() << "  [OK] Can write to current directory";
    } else {
        qDebug() << "  [FAIL] Cannot write to current directory!";
        qDebug() << "  Error:" << file.errorString();
    }
    
    // 2. Проверяем библиотечные пути
    qDebug() << "\n2. Library paths:";
    QStringList paths = QCoreApplication::libraryPaths();
    foreach (QString path, paths) {
        qDebug() << "  -" << path;
        
        // Проверяем наличие SQLite плагина
        QString sqlitePath = path + "/sqldrivers/qsqlite.dll";
        if (QFile::exists(sqlitePath)) {
            qDebug() << "    Found SQLite plugin at:" << sqlitePath;
        }
    }
    
    // 3. Проверяем доступные драйверы
    qDebug() << "\n3. Available SQL drivers:";
    QStringList drivers = QSqlDatabase::drivers();
    if (drivers.isEmpty()) {
        qDebug() << "  [WARNING] No SQL drivers found!";
    } else {
        foreach (QString driver, drivers) {
            qDebug() << "  -" << driver;
        }
    }
    
    // 4. Пробуем создать БД в памяти
    qDebug() << "\n4. Testing SQLite in-memory database...";
    {
        QSqlDatabase db = QSqlDatabase::addDatabase("QSQLITE", "memory_test");
        db.setDatabaseName(":memory:");
        
        if (db.open()) {
            qDebug() << "  [OK] In-memory SQLite works!";
            
            QSqlQuery query(db);
            if (query.exec("CREATE TABLE test (id INTEGER)")) {
                qDebug() << "  [OK] Can create tables";
            } else {
                qDebug() << "  [FAIL] Cannot create table:" << query.lastError().text();
            }
            db.close();
        } else {
            qDebug() << "  [FAIL] Cannot open in-memory database:" << db.lastError().text();
        }
    }
    QSqlDatabase::removeDatabase("memory_test");
    
    // 5. Пробуем создать файл БД
    qDebug() << "\n5. Testing file database...";
    {
        QString dbPath = QDir::currentPath() + "/test.db";
        QSqlDatabase db = QSqlDatabase::addDatabase("QSQLITE", "file_test");
        db.setDatabaseName(dbPath);
        
        if (db.open()) {
            qDebug() << "  [OK] File database created at:" << dbPath;
            
            QSqlQuery query(db);
            if (query.exec("CREATE TABLE test (id INTEGER)")) {
                qDebug() << "  [OK] Can create tables";
            } else {
                qDebug() << "  [FAIL] Cannot create table:" << query.lastError().text();
            }
            db.close();
            
            // Удаляем тестовый файл
            QFile::remove(dbPath);
        } else {
            qDebug() << "  [FAIL] Cannot open file database:" << db.lastError().text();
        }
    }
    QSqlDatabase::removeDatabase("file_test");
    
    // 6. Проверяем все найденные SQLite DLL
    qDebug() << "\n6. Looking for SQLite DLLs...";
    QStringList searchPaths;
    searchPaths << QCoreApplication::applicationDirPath()
                << QCoreApplication::applicationDirPath() + "/plugins"
                << QCoreApplication::applicationDirPath() + "/plugins/sqldrivers"
                << QDir::currentPath()
                << "E:/Qt/6.10.2/mingw_64/bin";
    
    foreach (QString path, searchPaths) {
        QDir dir(path);
        if (dir.exists()) {
            QStringList files = dir.entryList(QStringList() << "*sqlite*.dll", QDir::Files);
            foreach (QString file, files) {
                qDebug() << "  Found:" << path + "/" + file;
            }
        }
    }
    
    qDebug() << "\n=== DEBUG END ===";
    
    return 0;
}