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
    out << "$doc = $word.Documents.Open('" << inputPath.replace("/", "\\") << "')\n";

    for (auto it = replacements.begin(); it != replacements.end(); ++it) {
        QString find = it.key();
        QString replace = it.value().replace("'", "''");
        out << "$range = $doc.Content\n";
        out << "$range.Find.Execute('$find', $false, $false, $false, $false, $false, $true, $false, $false, '$replace', 2)\n";
    }

    out << "$doc.SaveAs('" << outputPath.replace("/", "\\") << "')\n";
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