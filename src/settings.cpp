#include "settings.h"
#include <QStandardPaths>
#include <QDir>
#include <QFile>
#include <QJsonDocument>
#include <QJsonObject>
#include <QApplication>

Settings* Settings::m_instance = nullptr;

Settings* Settings::instance()
{
    if (!m_instance) {
        m_instance = new Settings();
    }
    return m_instance;
}

Settings::Settings(QObject *parent)
    : QObject(parent)
{
    load();  // загружаем настройки при создании
}

void Settings::load()
{
    QFile file(settingsFilePath());
    if (file.open(QIODevice::ReadOnly)) {
        QJsonDocument doc = QJsonDocument::fromJson(file.readAll());
        QJsonObject obj = doc.object();

        m_databasePath = obj["databasePath"].toString(getDatabasePath());  // fallback
        m_templatesPath = obj["templatesPath"].toString(getTemplatesPath());
        m_defaultTemplate = obj["defaultTemplate"].toString("template.docx");
        m_claimsOutputPath = obj["claimsOutputPath"].toString(getClaimsOutputPath());
        m_companyName = obj["companyName"].toString("ООО Рога и Копыта");
        m_companySignature = obj["companySignature"].toString("Генеральный директор Иванов И.И.");

        file.close();
    } else {
        // Если файла нет — используются значения по умолчанию
        m_databasePath = getDatabasePath();
        m_templatesPath = getTemplatesPath();
        m_defaultTemplate = "template.docx";
        m_claimsOutputPath = getClaimsOutputPath();
        m_companyName = "ООО Рога и Копыта";
        m_companySignature = "Генеральный директор Иванов И.И.";
    }

    ensureDirectoriesExist();
}

void Settings::save()
{
    QJsonObject obj;
    obj["databasePath"] = m_databasePath;
    obj["templatesPath"] = m_templatesPath;
    obj["defaultTemplate"] = m_defaultTemplate;
    obj["claimsOutputPath"] = m_claimsOutputPath;
    obj["companyName"] = m_companyName;
    obj["companySignature"] = m_companySignature;

    QJsonDocument doc(obj);
    QFile file(settingsFilePath());
    if (file.open(QIODevice::WriteOnly)) {
        file.write(doc.toJson());
        file.close();
        qDebug() << "Настройки сохранены:" << settingsFilePath();
    } else {
        qWarning() << "Не удалось сохранить настройки:" << settingsFilePath();
    }
}

void Settings::ensureDirectoriesExist()
{
    QDir().mkpath(m_databasePath.left(m_databasePath.lastIndexOf('/')));
    QDir().mkpath(m_templatesPath);
    QDir().mkpath(m_claimsOutputPath);
    QDir().mkpath(QApplication::applicationDirPath() + "/config");  // для settings.json
}

QString Settings::settingsFilePath() const
{
    // QString configDir = QStandardPaths::writableLocation(QStandardPaths::AppConfigLocation);
    // QDir().mkpath(configDir);
    // return configDir + "/settings.json";
    return QApplication::applicationDirPath() + "/config/settings.json";
}

// === Геттеры с fallback ===

QString Settings::getDatabasePath() const
{
    // QString dataDir = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    // QDir().mkpath(dataDir);
    // return dataDir + "/claims.db";
    return QApplication::applicationDirPath() + "/data";
}

QString Settings::getTemplatesPath() const
{
    // QString path = QStandardPaths::writableLocation(QStandardPaths::DocumentsLocation) + "/ClaimManager/templates";
    // QDir().mkpath(path);
    // return path;
    return QApplication::applicationDirPath() + "/templates";
}

QString Settings::getDefaultTemplate() const
{
    return m_defaultTemplate;

}

QString Settings::getClaimsOutputPath() const
{
    // QString path = QStandardPaths::writableLocation(QStandardPaths::DocumentsLocation) + "/ClaimManager/claims";
    // QDir().mkpath(path);
    // return path;
    return QApplication::applicationDirPath() + "/output";
}

QString Settings::getCompanyName() const
{
    return m_companyName;
}

QString Settings::getCompanySignature() const
{
    return m_companySignature;
}

// === Сеттеры ===

void Settings::setDatabasePath(const QString &path)
{
    m_databasePath = path;
}

void Settings::setTemplatesPath(const QString &path)
{
    m_templatesPath = path;
}

void Settings::setDefaultTemplate(const QString &filename)
{
    m_defaultTemplate = filename;
}

void Settings::setClaimsOutputPath(const QString &path)
{
    m_claimsOutputPath = path;
}

void Settings::setCompanyName(const QString &name)
{
    m_companyName = name;
}

void Settings::setCompanySignature(const QString &signature)
{
    m_companySignature = signature;
}