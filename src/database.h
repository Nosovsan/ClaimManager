#ifndef DATABASE_H
#define DATABASE_H

#include <QObject>
#include <QSqlDatabase>
#include <QSqlQuery>

class Database : public QObject
{
    Q_OBJECT

public:
    explicit Database(QObject *parent = nullptr);
    bool connect();
    QSqlQuery getContractors();
    QSqlQuery getClaims();
    QSqlQuery getContractor(int id);
    QSqlQuery getTemplates();
    bool addClaim(int contractorId, const QString &claimNumber, const QDate &date, const QString &documentsJson);
    QSqlDatabase getDatabase() const { return m_db; }
    // bool addTestContractor();

private:
    void createTables();
    QSqlDatabase m_db;
    // void Database::createTables();
};

#endif // DATABASE_H



// class Database : public QObject
// {
//     Q_OBJECT
//
// public:
//     explicit Database(QObject *parent = nullptr);
//     ~Database();
//
//     bool connect();
//     bool isConnected() const;
//     // bool createTables();
//
//     // Контрагенты
//     bool addContractor(const QString &name, const QString &inn,
//                        const QString &ogrn, const QString &address);
//     bool updateContractor(int id, const QString &name, const QString &inn,
//                           const QString &ogrn, const QString &address);
//     bool deleteContractor(int id);
//     QSqlQuery getContractors();
//     QSqlQuery getContractor(int id);
//     // Contractor getContractorDetails(int id);
//
//     // Претензии
//     bool addClaim(int contractorId, const QString &claimNumber,
//                   const QDate &date, const QString &documentsJson);
//     bool updateClaim(int id, int contractorId, const QString &claimNumber,
//                      const QDate &date, const QString &documentsJson);
//     bool deleteClaim(int id);
//     QSqlQuery getClaims();
//     QSqlQuery getClaim(int id);
//     Claim getClaimDetails(int id);
//
//     // Шаблоны
//     bool addTemplate(const QString &name, const QString &filePath);
//     bool deleteTemplate(int id);
//     QSqlQuery getTemplates();
//     // QSqlQuery getTemplate(int id);
//
//     // --- Helpers ---
//     QSqlQuery getContractorDetails(int contractorId);
//
// private:
//     QSqlDatabase m_db;
//     static bool createTables();
// };
//
// #endif // DATABASE_H