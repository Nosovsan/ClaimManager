#ifndef TEMPLATE_H
#define TEMPLATE_H

#include <QString>
#include <QFile>
#include <QDateTime>

class Template
{
public:
    Template();
    Template(int id, const QString &name, const QString &filePath);
    
    int getId() const { return m_id; }
    QString getName() const { return m_name; }
    QString getFilePath() const { return m_filePath; }
    
    void setId(int id) { m_id = id; }
    void setName(const QString &name) { m_name = name; }
    void setFilePath(const QString &filePath) { m_filePath = filePath; }
    
    bool loadContent(QString &content) const;
    bool saveContent(const QString &content);
    bool copyTo(const QString &destinationPath) const;
    
    bool isValid() const;
    
    QString getFileExtension() const;
    QString getFileName() const;
    QString getBaseName() const;
    QDateTime getLastModified() const;
    qint64 getFileSize() const;
    
    QJsonObject toJson() const;
    static Template fromJson(const QJsonObject &json);

private:
    int m_id;
    QString m_name;
    QString m_filePath;
};

#endif // TEMPLATE_H