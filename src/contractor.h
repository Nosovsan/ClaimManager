#ifndef CONTRACTOR_H
#define CONTRACTOR_H

#include <QString>
#include <QJsonObject>

class Contractor
{
public:
    Contractor();
    Contractor(int id, const QString &name, const QString &inn,
               const QString &ogrn, const QString &address);
    
    int getId() const { return m_id; }
    QString getName() const { return m_name; }
    QString getInn() const { return m_inn; }
    QString getOgrn() const { return m_ogrn; }
    QString getAddress() const { return m_address; }
    
    void setId(int id) { m_id = id; }
    void setName(const QString &name) { m_name = name; }
    void setInn(const QString &inn) { m_inn = inn; }
    void setOgrn(const QString &ogrn) { m_ogrn = ogrn; }
    void setAddress(const QString &address) { m_address = address; }
    
    bool isValid() const;
    QString toString() const;
    QJsonObject toJson() const;
    
    static Contractor fromJson(const QJsonObject &json);

private:
    int m_id;
    QString m_name;
    QString m_inn;
    QString m_ogrn;
    QString m_address;
};

#endif // CONTRACTOR_H