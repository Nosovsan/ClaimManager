#ifndef SETTINGS_H
#define SETTINGS_H

#include <QObject>
#include <QString>

class Settings : public QObject
{
    Q_OBJECT

public:
    static Settings* instance();

    // Геттеры
    QString getDatabasePath() const;
    QString getTemplatesPath() const;
    QString getDefaultTemplate() const;
    QString getClaimsOutputPath() const;
    QString getCompanyName() const;
    QString getCompanySignature() const;

    // Сеттеры
    void setDatabasePath(const QString &path);
    void setTemplatesPath(const QString &path);
    void setDefaultTemplate(const QString &filename);
    void setClaimsOutputPath(const QString &path);
    void setCompanyName(const QString &name);
    void setCompanySignature(const QString &signature);

    // Другие методы
    void save();
    void ensureDirectoriesExist();

private:
    explicit Settings(QObject *parent = nullptr);
    static Settings* m_instance;

    // Внутренние поля
    QString m_databasePath;
    QString m_templatesPath;
    QString m_defaultTemplate;
    QString m_claimsOutputPath;
    QString m_companyName;
    QString m_companySignature;

    // Файл настроек
    QString settingsFilePath() const;
    void load();  // загрузка из файла
};
#endif // SETTINGS_H