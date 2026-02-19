#include "docxreplacer.h"
#include <QDir>
#include <QTemporaryFile>
#include <QProcess>
#include <QStandardPaths>
#include <QTextStream>
#include <QDebug>

DocxReplacer::DocxReplacer(QObject *parent)
    : QObject(parent)
{
}

bool DocxReplacer::replaceInDocx(const QString &inputPath,
                                 const QHash<QString, QString> &replacements,
                                 const QString &outputPath)
{
    QTemporaryFile scriptFile(QDir::tempPath() + "/replace_docx_XXXXXX.ps1");
    if (!scriptFile.open()) {
        qWarning() << "Cannot create temporary PowerShell script";
        return false;
    }

    QTextStream out(&scriptFile);
    out << "$word = New-Object -ComObject Word.Application\n";
    out << "$word.Visible = $false\n";

    QString winInputPath = inputPath;
    winInputPath.replace("/", "\\");
    out << "$doc = $word.Documents.Open('" << winInputPath.toUtf8().constData() << "')\n";

    for (auto it = replacements.begin(); it != replacements.end(); ++it) {
        QString find = it.key();
        QString replace = it.value();

        find.replace("'", "''");
        replace.replace("'", "''");

        out << "$range = $doc.Content\n";
        out << QString("$range.Find.Execute('%1', $false, $false, $false, $false, $false, $true, $false, $false, '%2', 2)\n")
                   .arg(find, replace).toUtf8().constData();
    }

    QString winOutputPath = outputPath;
    winOutputPath.replace("/", "\\");
    out << "$doc.SaveAs('" << winOutputPath.toUtf8().constData() << "')\n";
    out << "$doc.Close()\n";
    out << "$word.Quit()\n";

    scriptFile.close();

    QProcess process;
    process.start("powershell", QStringList()
                  << "-ExecutionPolicy" << "Bypass"
                  << "-File" << scriptFile.fileName());

    if (!process.waitForStarted()) {
        qWarning() << "PowerShell not started:" << process.errorString();
        return false;
    }

    if (!process.waitForFinished(30000)) {
        process.kill();
        qWarning() << "PowerShell timeout";
        return false;
    }

    bool success = process.exitCode() == 0;
    if (!success) {
        qWarning() << "PowerShell error:" << process.readAllStandardError();
    }

    return success;
}