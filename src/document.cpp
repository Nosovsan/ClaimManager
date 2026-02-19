#include "document.h"
#include <QJsonObject>

QJsonObject Document::toJson() const
{
    return QJsonObject{
        {"number", number},
        {"date", date.toString("yyyy-MM-dd")},
        {"amount", amount}
    };
}

Document Document::fromJson(const QJsonObject &json)
{
    Document doc;
    doc.number = json["number"].toString();
    QString dateString = json["date"].toString();
    if (!dateString.isEmpty()) {
        doc.date = QDate::fromString(dateString, "yyyy-MM-dd");
    } else {
        doc.date = QDate();
    }
    doc.amount = json["amount"].toDouble();
    return doc;
}