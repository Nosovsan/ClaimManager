#include "docxgenerator.h"
#include "settings.h"
#include "claim.h"
#include <QFile>
#include <QDir>
#include <QProcess>
#include <QTemporaryFile>
#include <QJsonDocument>
#include <QJsonObject>

DocxGenerator::DocxGenerator(QObject *parent)
    : QObject(parent)
    , m_settings(Settings::instance())
{
}

bool DocxGenerator::generateClaim(int contractorId, const QString &claimNumber,
                                  const QDate &date, const QList<Document> &documents,
                                  const QString &templatePath)
{
    QHash<QString, QString> placeholders = {
        {"{claim_number}", claimNumber},
        {"{claim_date}", date.toString("dd.MM.yyyy")},
        {"{total_amount}", QString::number(calculateTotalAmount(documents), 'f', 2)},
        {"{documents_list}", formatDocumentsList(documents)},
        {"{documents_table}", formatDocumentsTable(documents)}
    };

    // Пример: выходной путь
    QString outputPath = QDir::tempPath() + "/claim_output.docx";

    return generateTextFile(placeholders, outputPath); // ← временно, для теста
}

double DocxGenerator::calculateTotalAmount(const QList<Document> &documents)
{
    double total = 0.0;
    for (const auto &doc : documents) {
        total += doc.amount;
    }
    return total;
}

QString DocxGenerator::formatDocumentsList(const QList<Document> &documents)
{
    QString list;
    for (const auto &doc : documents) {
        list += QString("Документ №%1 от %2 на сумму %3 руб.\n")
                    .arg(doc.number)
                    .arg(doc.date.toString("dd.MM.yyyy"))
                    .arg(QString::number(doc.amount, 'f', 2));
    }
    return list;
}

QString DocxGenerator::formatDocumentsTable(const QList<Document> &documents)
{
    QString table = "<table border='1' cellpadding='5'>"
                    "<tr><th>№ документа</th><th>Дата</th><th>Сумма</th></tr>";

    for (const auto &doc : documents) {
        table += QString("<tr><td>%1</td><td>%2</td><td>%3</td></tr>")
                     .arg(doc.number)
                     .arg(doc.date.toString("dd.MM.yyyy"))
                     .arg(QString::number(doc.amount, 'f', 2));
    }

    table += "</table>";
    return table;
}

bool DocxGenerator::generateTextFile(const QHash<QString, QString> &placeholders,
                                     const QString &outputPath)
{
    QFile file(outputPath);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        qWarning() << "Cannot write to file:" << outputPath;
        return false;
    }

    QTextStream out(&file);
    out << "Генерация претензии\n";
    for (auto it = placeholders.begin(); it != placeholders.end(); ++it) {
        out << it.key() << " -> " << it.value() << "\n";
    }
    file.close();

    qDebug() << "Файл сформирован:" << outputPath;
    return true;
}

bool DocxGenerator::generateSimpleClaim(const QString &claimNumber, const QDate &date,
                                        const QList<Document> &documents,
                                        const QString &outputPath)
{
    QHash<QString, QString> placeholders = {
        {"{claim_number}", claimNumber},
        {"{claim_date}", date.toString("dd.MM.yyyy")},
        {"{total_amount}", QString::number(calculateTotalAmount(documents), 'f', 2)},
        {"{documents_list}", formatDocumentsList(documents)},
        {"{documents_table}", formatDocumentsTable(documents)}
    };

    return generateTextFile(placeholders, outputPath);
}