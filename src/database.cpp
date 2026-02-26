#include "database.h"
#include <QSqlQuery>
#include <QSqlError>
#include <QDir>
#include <QFile>
#include <QDebug>

Database::Database(QObject *parent)
    : QObject(parent)
    , m_db(QSqlDatabase::addDatabase("QSQLITE"))
{
    m_db.setDatabaseName("claims.db");  // будет в текущей директории
}

bool Database::connect()
{
    if (m_db.isOpen()) {
        return true;
    }

    // Убедимся, что файл базы данных доступен
    QString dbPath = QDir::currentPath() + "/claims.db";
    m_db.setDatabaseName(dbPath);

    if (!m_db.open()) {
        qWarning() << "❌ Не удалось открыть БД:" << m_db.lastError().text();
        return false;
    }

    // Создаём таблицы при необходимости
    createTables();
    return true;
}

void Database::createTables()
{
    QSqlQuery query;

    // Таблица контрагентов
    query.exec(R"(
        CREATE TABLE IF NOT EXISTS contractors (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            name TEXT NOT NULL,
            inn TEXT,
            ogrn TEXT,
            address TEXT
        )
    )");

    // Таблица претензий
    query.exec(R"(
        CREATE TABLE IF NOT EXISTS claims (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            contractor_id INTEGER NOT NULL,
            claim_number TEXT NOT NULL,
            claim_date DATE NOT NULL,
            documents_json TEXT,
            FOREIGN KEY(contractor_id) REFERENCES contractors(id)
        )
    )");

    // Таблица шаблонов
    query.exec(R"(
        CREATE TABLE IF NOT EXISTS templates (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            name TEXT NOT NULL,
            path TEXT NOT NULL
        )
    )");

    // Добавим шаблон по умолчанию, если нет
    query.prepare("INSERT OR IGNORE INTO templates (name, path) VALUES (?, ?)");
    query.addBindValue("Шаблон по умолчанию");
    query.addBindValue("templates/template.docx");
    query.exec();
}

QSqlQuery Database::getContractors()
{
    QSqlQuery query;
    query.exec("SELECT id, name, inn, ogrn, address FROM contractors ORDER BY name");
    return query;
}

QSqlQuery Database::getClaims()
{
    QSqlQuery query;
    query.exec(R"(
        SELECT id, contractor_id, claim_number, claim_date, documents_json
        FROM claims
        ORDER BY claim_date DESC
    )");
    return query;
}

QSqlQuery Database::getContractor(int id)
{
    QSqlQuery query;
    query.prepare("SELECT name FROM contractors WHERE id = ?");
    query.addBindValue(id);
    query.exec();
    return query;
}

QSqlQuery Database::getTemplates()
{
    QSqlQuery query;
    query.exec("SELECT id, name, path FROM templates ORDER BY name");
    return query;
}

bool Database::addClaim(int contractorId, const QString &claimNumber, const QDate &date, const QString &documentsJson)
{
    QSqlQuery query;
    query.prepare(R"(
        INSERT INTO claims (contractor_id, claim_number, claim_date, documents_json)
        VALUES (?, ?, ?, ?)
    )");
    query.addBindValue(contractorId);
    query.addBindValue(claimNumber);
    query.addBindValue(date);
    query.addBindValue(documentsJson);

    if (!query.exec()) {
        qWarning() << "Failed to insert claim:" << query.lastError().text();
        return false;
    }
    return true;
}

// bool Database::addTestContractor()
// {
//     QSqlQuery query(m_db);
//     return query.exec(R"(
//         INSERT INTO contractors (name, inn, ogrn, address)
//         VALUES ('ООО "Ромашка"', '1234567890', '1234567890123', 'г. Москва, ул. Ленина, д. 1')
//     )");
// }