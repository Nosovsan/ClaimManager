#ifndef DOCUMENT_H
#define DOCUMENT_H

#include <QString>
#include <QDate>        // ← добавлено!
#include <QJsonObject>

struct Document
{
    QString number;
    QDate date;
    double amount;

    // Конструктор
    Document(const QString &num = "", double amt = 0.0)
        : number(num), amount(amt), date(QDate::currentDate()) {}

    QJsonObject toJson() const;
    static Document fromJson(const QJsonObject &json);
};

#endif // DOCUMENT_H