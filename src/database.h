#ifndef DATABASE_H
#define DATABASE_H

#include <QObject>
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>
#include <QFile>
#include <QDir>
#include <QDebug>
#include "contractor.h"
#include "claim.h"
#include "template.h"
#include "settings.h"

class Database : public QObject
{
    Q_OBJECT

public:
    explicit Database(QObject *parent = nullptr);
    ~Database();
    
    bool connect();
    bool isConnected() const;
    // bool createTables();
    
    // Контрагенты
    bool addContractor(const QString &name, const QString &inn, 
                       const QString &ogrn, const QString &address);
    bool updateContractor(int id, const QString &name, const QString &inn,
                          const QString &ogrn, const QString &address);
    bool deleteContractor(int id);
    QSqlQuery getContractors();
    QSqlQuery getContractor(int id);
    // Contractor getContractorDetails(int id);

    // Претензии
    bool addClaim(int contractorId, const QString &claimNumber,
                  const QDate &date, const QString &documentsJson);
    bool updateClaim(int id, int contractorId, const QString &claimNumber,
                     const QDate &date, const QString &documentsJson);
    bool deleteClaim(int id);
    QSqlQuery getClaims();
    QSqlQuery getClaim(int id);
    Claim getClaimDetails(int id);
    
    // Шаблоны
    bool addTemplate(const QString &name, const QString &filePath);
    bool deleteTemplate(int id);
    QSqlQuery getTemplates();
    // QSqlQuery getTemplate(int id);

    // --- Helpers ---
    QSqlQuery getContractorDetails(int contractorId);
    
private:
    QSqlDatabase m_db;
    static bool createTables();
};

#endif // DATABASE_H