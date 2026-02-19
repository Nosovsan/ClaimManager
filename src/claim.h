#ifndef CLAIM_H
#define CLAIM_H

#include <QString>
#include <QDate>
#include <QList>
#include "document.h"
#include <QDate>

class Claim
{
public:
    Claim();
    Claim(int id, int contractorId, const QString &claimNumber,
          const QDate &date, const QList<Document> &documents);

    // Геттеры и сеттеры
    int id() const;
    void setId(int newId);

    int contractorId() const;
    void setContractorId(int newContractorId);

    const QString &claimNumber() const;
    void setClaimNumber(const QString &newClaimNumber);

    const QDate &date() const;
    void setDate(const QDate &newDate);

    const QList<Document> &documents() const;
    void setDocuments(const QList<Document> &newDocuments);

    // === Методы для работы с JSON (без хранения строки) ===
    QString getDocumentsJson() const;              // ← вычисляется из m_documents
    void setDocumentsFromJson(const QString &json); // ← заполняет m_documents

    // === Для отображения в таблице ===
    const QString &contractorName() const;
    void setContractorName(const QString &name);

    // Логика
    double getTotalAmount() const;
    QString toString() const;
    QJsonObject toJson() const;
    bool isValid() const;
    static Claim fromJson(const QJsonObject &json);

private:
    int m_id;
    int m_contractorId;
    QString m_claimNumber;
    QDate m_date;
    QList<Document> m_documents;
    QString m_contractorName;
};

#endif // CLAIM_H