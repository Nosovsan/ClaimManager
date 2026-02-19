#include "contractor.h"

Contractor::Contractor()
    : m_id(-1)
    , m_name("")
    , m_inn("")
    , m_ogrn("")
    , m_address("")
{
}

Contractor::Contractor(int id, const QString &name, const QString &inn,
                       const QString &ogrn, const QString &address)
    : m_id(id)
    , m_name(name)
    , m_inn(inn)
    , m_ogrn(ogrn)
    , m_address(address)
{
}

bool Contractor::isValid() const
{
    return !m_name.isEmpty() && m_id >= 0;
}

QString Contractor::toString() const
{
    return QString("Контрагент: %1\nИНН: %2\nОГРН: %3\nАдрес: %4")
        .arg(m_name)
        .arg(m_inn)
        .arg(m_ogrn)
        .arg(m_address);
}

QJsonObject Contractor::toJson() const
{
    return QJsonObject{
        {"id", m_id},
        {"name", m_name},
        {"inn", m_inn},
        {"ogrn", m_ogrn},
        {"address", m_address}
    };
}

Contractor Contractor::fromJson(const QJsonObject &json)
{
    return Contractor(
        json["id"].toInt(),
        json["name"].toString(),
        json["inn"].toString(),
        json["ogrn"].toString(),
        json["address"].toString()
    );
}