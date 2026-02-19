#include "claim.h"
#include "docxgenerator.h"
#include "document.h"
#include <QJsonArray>
#include <QJsonDocument>

Claim::Claim()
    : m_id(-1)
    , m_contractorId(-1)
    , m_date(QDate::currentDate())
{
}

Claim::Claim(int id, int contractorId, const QString &claimNumber,
             const QDate &date, const QList<Document> &documents)
    : m_id(id)
    , m_contractorId(contractorId)
    , m_claimNumber(claimNumber)
    , m_date(date)
    , m_documents(documents)
{
}

// === Работа с JSON ===

QString Claim::getDocumentsJson() const
{
    QJsonArray docsArray;
    for (const auto &doc : m_documents) {
        docsArray.append(doc.toJson());
    }
    QJsonDocument doc(docsArray);
    return doc.toJson(QJsonDocument::Compact);
}

void Claim::setDocumentsFromJson(const QString &json)
{
    m_documents.clear();
    QJsonDocument doc = QJsonDocument::fromJson(json.toUtf8());
    if (doc.isArray()) {
        QJsonArray array = doc.array();
        for (const auto &item : array) {
            if (item.isObject()) {
                m_documents.append(Document::fromJson(item.toObject()));
            }
        }
    }
}

// === Для отображения контрагента ===

const QString &Claim::contractorName() const
{
    return m_contractorName;
}

void Claim::setContractorName(const QString &name)
{
    m_contractorName = name;
}

// === Логика ===

double Claim::getTotalAmount() const
{
    double total = 0.0;
    for (const auto &doc : m_documents) {
        total += doc.amount;
    }
    return total;
}

QString Claim::toString() const
{
    QString result = QString("Претензия №%1\nДата: %2\n")
        .arg(m_claimNumber)
        .arg(m_date.toString("dd.MM.yyyy"));

    result += "Документы:\n";
    for (const auto &doc : m_documents) {
        result += QString("  - %1: %2 руб.\n")
            .arg(doc.number)
            .arg(QString::number(doc.amount, 'f', 2));
    }

    result += QString("\nИтого: %1 руб.").arg(QString::number(getTotalAmount(), 'f', 2));
    return result;
}

QJsonObject Claim::toJson() const
{
    QJsonArray docsArray;
    for (const auto &doc : m_documents) {
        docsArray.append(doc.toJson());
    }

    return QJsonObject{
        {"id", m_id},
        {"contractor_id", m_contractorId},
        {"claim_number", m_claimNumber},
        {"date", m_date.toString("yyyy-MM-dd")},
        {"documents", docsArray},
        {"total_amount", getTotalAmount()}
    };
}

bool Claim::isValid() const
{
    return !m_claimNumber.isEmpty() &&
           m_contractorId > 0 &&
           !m_documents.isEmpty() &&
           m_date.isValid();
}

Claim Claim::fromJson(const QJsonObject &json)
{
    Claim claim;
    claim.m_id = json["id"].toInt();
    claim.m_contractorId = json["contractor_id"].toInt();
    claim.m_claimNumber = json["claim_number"].toString();
    claim.m_date = QDate::fromString(json["date"].toString(), "yyyy-MM-dd");

    QJsonArray docsArray = json["documents"].toArray();
    for (const auto &item : docsArray) {
        claim.m_documents.append(Document::fromJson(item.toObject()));
    }

    return claim;
}

// === Геттеры/сеттеры ===

int Claim::id() const
{
    return m_id;
}

void Claim::setId(int newId)
{
    m_id = newId;
}

int Claim::contractorId() const
{
    return m_contractorId;
}

void Claim::setContractorId(int newContractorId)
{
    m_contractorId = newContractorId;
}

const QString &Claim::claimNumber() const
{
    return m_claimNumber;
}

void Claim::setClaimNumber(const QString &newClaimNumber)
{
    m_claimNumber = newClaimNumber;
}

const QDate &Claim::date() const
{
    return m_date;
}

void Claim::setDate(const QDate &newDate)
{
    m_date = newDate;
}

const QList<Document> &Claim::documents() const
{
    return m_documents;
}

void Claim::setDocuments(const QList<Document> &newDocuments)
{
    m_documents = newDocuments;
}