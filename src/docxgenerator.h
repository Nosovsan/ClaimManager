#ifndef DOCXGENERATOR_H
#define DOCXGENERATOR_H

#include <QObject>
#include <QString>
#include <QDate>
#include <QHash>
#include "claim.h"
#include "document.h"

// Forward declaration
class Settings;

class DocxGenerator : public QObject
{
    Q_OBJECT

public:
    explicit DocxGenerator(QObject *parent = nullptr);

    // Основной метод генерации
    bool generateClaim(int contractorId, const QString &claimNumber,
                      const QDate &date, const QList<Document> &documents,
                      const QString &templatePath = "");

    // Генерация текстового файла (fallback)
    bool generateTextFile(const QHash<QString, QString> &placeholders,
                         const QString &outputPath);

    // Генерация простой претензии без шаблона
    bool generateSimpleClaim(const QString &claimNumber, const QDate &date,
                           const QList<Document> &documents,
                           const QString &outputPath);

private:
    Settings *m_settings;

    // Вспомогательные методы
    QString formatDocumentsList(const QList<Document> &documents);
    QString formatDocumentsTable(const QList<Document> &documents);
    double calculateTotalAmount(const QList<Document> &documents);
};

#endif // DOCXGENERATOR_H