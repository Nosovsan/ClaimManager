#include "database.h"
#include "settings.h"
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QDir>
#include <QDebug>

bool Database::connect()
{
    // Убедимся, что путь к БД существует
    QString dbPath = Settings::instance()->getDatabasePath();
    QFileInfo info(dbPath);
    if (!info.dir().exists()) {
        info.dir().mkpath(".");
    }

    // Создаём подключение
    m_db = QSqlDatabase::addDatabase("QSQLITE");
    m_db.setDatabaseName(dbPath);

    if (!m_db.open()) {
        qDebug() << "❌ Не удалось открыть БД:" << m_db.lastError().text();
        return false;
    }

    qDebug() << "✅ База данных открыта:" << dbPath;
    return createTables();
}

bool Database::isConnected() const
{
    return m_db.isOpen();
}

// === Контрагенты ===

bool Database::addContractor(const QString &name, const QString &inn,
                             const QString &ogrn, const QString &address)
{
    QSqlQuery query;
    query.prepare("INSERT INTO contractors (name, inn, ogrn, address) VALUES (?, ?, ?, ?)");
    query.addBindValue(name);
    query.addBindValue(inn);
    query.addBindValue(ogrn);
    query.addBindValue(address);
    if (!query.exec()) {
        qWarning() << "Failed to add contractor:" << query.lastError().text();
        return false;
    }
    return true;
}

bool Database::updateContractor(int id, const QString &name, const QString &inn,
                                const QString &ogrn, const QString &address)
{
    QSqlQuery query;
    query.prepare("UPDATE contractors SET name = ?, inn = ?, ogrn = ?, address = ? WHERE id = ?");
    query.addBindValue(name);
    query.addBindValue(inn);
    query.addBindValue(ogrn);
    query.addBindValue(address);
    query.addBindValue(id);
    if (!query.exec()) {
        qWarning() << "Failed to update contractor:" << query.lastError().text();
        return false;
    }
    return true;
}

bool Database::deleteContractor(int id)
{
    QSqlQuery query;
    query.prepare("DELETE FROM contractors WHERE id = ?");
    query.addBindValue(id);
    if (!query.exec()) {
        qWarning() << "Failed to delete contractor:" << query.lastError().text();
        return false;
    }
    return true;
}

QSqlQuery Database::getContractors()
{
    QSqlQuery query;
    query.prepare("SELECT id, name, inn, ogrn, address FROM contractors ORDER BY name");
    if (!query.exec()) {
        qWarning() << "Failed to get contractors:" << query.lastError().text();
    }
    return query;
}

QSqlQuery Database::getContractor(int id)
{
    QSqlQuery query;
    query.prepare("SELECT id, name, inn, ogrn, address FROM contractors WHERE id = ?");
    query.addBindValue(id);
    if (!query.exec()) {
        qWarning() << "Failed to get contractor:" << query.lastError().text();
    }
    return query;
}

// === Претензии ===

bool Database::addClaim(int contractorId, const QString &claimNumber,
                        const QDate &date, const QString &documentsJson)
{
    QSqlQuery query;
    query.prepare("INSERT INTO claims (contractor_id, claim_number, date, documents_json) VALUES (?, ?, ?, ?)");
    query.addBindValue(contractorId);
    query.addBindValue(claimNumber);
    query.addBindValue(date);
    query.addBindValue(documentsJson);  // ← передаём JSON строку
    if (!query.exec()) {
        qWarning() << "Failed to add claim:" << query.lastError().text();
        return false;
    }
    return true;
}

bool Database::updateClaim(int id, int contractorId, const QString &claimNumber,
                           const QDate &date, const QString &documentsJson)
{
    QSqlQuery query;
    query.prepare("UPDATE claims SET contractor_id = ?, claim_number = ?, date = ?, documents_json = ? WHERE id = ?");
    query.addBindValue(contractorId);
    query.addBindValue(claimNumber);
    query.addBindValue(date);
    query.addBindValue(documentsJson);
    query.addBindValue(id);
    if (!query.exec()) {
        qWarning() << "Failed to update claim:" << query.lastError().text();
        return false;
    }
    return true;
}

bool Database::deleteClaim(int id)
{
    QSqlQuery query;
    query.prepare("DELETE FROM claims WHERE id = ?");
    query.addBindValue(id);
    if (!query.exec()) {
        qWarning() << "Failed to delete claim:" << query.lastError().text();
        return false;
    }
    return true;
}

QSqlQuery Database::getClaims()
{
    QSqlQuery query;
    query.prepare(R"(
        SELECT c.id, c.contractor_id, c.claim_number, c.date, c.documents_json, co.name
        FROM claims c
        JOIN contractors co ON c.contractor_id = co.id
        ORDER BY c.date DESC
    )");
    if (!query.exec()) {
        qWarning() << "Failed to get claims:" << query.lastError().text();
    }
    return query;
}

QSqlQuery Database::getClaim(int id)
{
    QSqlQuery query;
    query.prepare(R"(
        SELECT c.id, c.contractor_id, c.claim_number, c.date, c.documents_json, co.name
        FROM claims c
        JOIN contractors co ON c.contractor_id = co.id
        WHERE c.id = ?
    )");
    query.addBindValue(id);
    if (!query.exec()) {
        qWarning() << "Failed to get claim:" << query.lastError().text();
    }
    return query;
}

Claim Database::getClaimDetails(int id)
{
    Claim claim;
    auto query = getClaim(id);
    if (query.next()) {
        claim.setId(query.value(0).toInt());
        claim.setContractorId(query.value(1).toInt());
        claim.setClaimNumber(query.value(2).toString());
        claim.setDate(query.value(3).toDate());
        claim.setDocumentsFromJson(query.value(4).toString());  // ✅ используем setDocumentsFromJson
        claim.setContractorName(query.value(5).toString());     // ✅ устанавливаем имя контрагента
    }
    return claim;
}

// === Шаблоны ===

bool Database::addTemplate(const QString &name, const QString &filePath)
{
    QSqlQuery query;
    query.prepare("INSERT INTO templates (name, file_path) VALUES (?, ?)");
    query.addBindValue(name);
    query.addBindValue(filePath);
    if (!query.exec()) {
        qWarning() << "Failed to add template:" << query.lastError().text();
        return false;
    }
    return true;
}

bool Database::deleteTemplate(int id)
{
    QSqlQuery query;
    query.prepare("DELETE FROM templates WHERE id = ?");
    query.addBindValue(id);
    if (!query.exec()) {
        qWarning() << "Failed to delete template:" << query.lastError().text();
        return false;
    }
    return true;
}

QSqlQuery Database::getTemplates()
{
    QSqlQuery query;
    query.prepare("SELECT id, name, file_path FROM templates ORDER BY name");
    if (!query.exec()) {
        qWarning() << "Failed to get templates:" << query.lastError().text();
    }
    return query;
}

// === Helpers ===

QSqlQuery Database::getContractorDetails(int contractorId)
{
    return getContractor(contractorId);
}