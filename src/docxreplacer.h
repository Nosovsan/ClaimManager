#ifndef DOCXREPLACER_H
#define DOCXREPLACER_H

#include <QObject>
#include <QString>
#include <QHash>

class DocxReplacer : public QObject
{
    Q_OBJECT

public:
    explicit DocxReplacer(QObject *parent = nullptr);

    // Заменяет метки в .docx
    bool replaceInDocx(const QString &inputPath,
                      const QHash<QString, QString> &replacements,
                      const QString &outputPath);
};

#endif // DOCXREPLACER_H

// #ifndef DOCXREPLACER_H
// #define DOCXREPLACER_H
//
// #include <QObject>
// #include <QString>
// #include <QHash>
//
// class DocxReplacer : public QObject
// {
//     Q_OBJECT
//
// public:
//     explicit DocxReplacer(QObject *parent = nullptr);
//
//     // Основной метод: заменяет метки в шаблоне .docx
//     bool replaceInDocx(const QString &templatePath,
//                       const QHash<QString, QString> &placeholders,
//                       const QString &outputPath);
//
//     // Проверяет, является ли файл .docx
//     static bool isDocxFile(const QString &filePath);
//
//     // Стандартные метки для претензии
//     static QHash<QString, QString> getDefaultPlaceholders();
//
// #ifdef Q_OS_WIN
// private:
//     bool replaceWithPowerShell(const QString &docxPath,
//                               const QHash<QString, QString> &placeholders);
// #endif
// };
//
// #endif // DOCXREPLACER_H