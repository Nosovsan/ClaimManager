#include "template.h"
#include <QFile>
#include <QTextStream>
#include <QFileInfo>
#include <QDir>
#include <QDebug>
#include <QJsonObject>

Template::Template()
    : m_id(-1)
    , m_name("")
    , m_filePath("")
{
}

Template::Template(int id, const QString &name, const QString &filePath)
    : m_id(id)
    , m_name(name)
    , m_filePath(filePath)
{
}

bool Template::loadContent(QString &content) const
{
    QFile file(m_filePath);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        qDebug() << "Cannot open template file:" << m_filePath;
        return false;
    }
    
    QTextStream stream(&file);
    #if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
    stream.setCodec("UTF-8");
    #else
    stream.setEncoding(QStringConverter::Utf8);
    #endif
    content = stream.readAll();
    file.close();
    
    return true;
}

bool Template::saveContent(const QString &content)
{
    QFile file(m_filePath);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        qDebug() << "Cannot open template file for writing:" << m_filePath;
        return false;
    }
    
    QTextStream stream(&file);
    #if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
    stream.setCodec("UTF-8");
    #else
    stream.setEncoding(QStringConverter::Utf8);
    #endif
    stream << content;
    file.close();
    
    return true;
}

bool Template::copyTo(const QString &destinationPath) const
{
    if (!QFile::exists(m_filePath)) {
        qDebug() << "Source template file doesn't exist:" << m_filePath;
        return false;
    }
    
    QFileInfo destInfo(destinationPath);
    QDir destDir = destInfo.dir();
    if (!destDir.exists()) {
        destDir.mkpath(".");
    }
    
    return QFile::copy(m_filePath, destinationPath);
}

bool Template::isValid() const
{
    return !m_name.isEmpty() && 
           !m_filePath.isEmpty() && 
           QFile::exists(m_filePath);
}

QString Template::getFileExtension() const
{
    QFileInfo info(m_filePath);
    return info.suffix().toLower();
}

QString Template::getFileName() const
{
    QFileInfo info(m_filePath);
    return info.fileName();
}

QString Template::getBaseName() const
{
    QFileInfo info(m_filePath);
    return info.baseName();
}

QDateTime Template::getLastModified() const
{
    QFileInfo info(m_filePath);
    return info.lastModified();
}

qint64 Template::getFileSize() const
{
    QFileInfo info(m_filePath);
    return info.size();
}

QJsonObject Template::toJson() const
{
    return QJsonObject{
        {"id", m_id},
        {"name", m_name},
        {"file_path", m_filePath}
    };
}

Template Template::fromJson(const QJsonObject &json)
{
    return Template(
        json["id"].toInt(),
        json["name"].toString(),
        json["file_path"].toString()
    );
}