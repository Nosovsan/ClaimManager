#include "settingsdialog.h"
#include "ui_settingsdialog.h"  // ← Это сгенерированный заголовок
#include "settings.h"

#include <QFileDialog>
#include <QDir>
#include <QMessageBox>

SettingsDialog::SettingsDialog(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::SettingsDialog)  // создаём UI
{
    ui->setupUi(this);
    loadSettings();
    setupConnections();
}

SettingsDialog::~SettingsDialog()
{
    delete ui;  // освобождаем память
}

void SettingsDialog::loadSettings()
{
    Settings *settings = Settings::instance();
    ui->editDatabasePath->setText(settings->getDatabasePath());
    ui->editTemplatesPath->setText(settings->getTemplatesPath());
    ui->editOutputPath->setText(settings->getClaimsOutputPath());
    ui->editDefaultTemplate->setText(settings->getDefaultTemplate());
    ui->editCompanyName->setText(settings->getCompanyName());
    ui->editCompanySignature->setText(settings->getCompanySignature());
}

void SettingsDialog::setupConnections()
{
    connect(ui->browseDatabase, &QPushButton::clicked, this, [this]() {
        QString dir = QFileDialog::getExistingDirectory(this, "Выберите папку для базы данных",
                                                        ui->editDatabasePath->text());
        if (!dir.isEmpty()) {
            // ui->editDatabasePath->setText(QDir(dir).filePath("claims.db"));
            ui->editDatabasePath->setText(dir);
        }
    });

    connect(ui->browseTemplates, &QPushButton::clicked, this, [this]() {
        QString dir = QFileDialog::getExistingDirectory(this, "Выберите папку с шаблонами",
                                                        ui->editTemplatesPath->text());
        if (!dir.isEmpty()) {
            ui->editTemplatesPath->setText(dir);
        }
    });

    connect(ui->browseOutput, &QPushButton::clicked, this, [this]() {
        QString dir = QFileDialog::getExistingDirectory(this, "Выберите папку для сохранения претензий",
                                                        ui->editOutputPath->text());
        if (!dir.isEmpty()) {
            ui->editOutputPath->setText(dir);
        }
    });
}

void SettingsDialog::accept()
{
    if (!QDir().mkpath(ui->editDatabasePath->text())) {
        QMessageBox::warning(this, "Ошибка", "Не удалось создать путь к базе данных:\n" + ui->editDatabasePath->text());
        return;
    }

    if (!QDir().mkpath(ui->editTemplatesPath->text())) {
        QMessageBox::warning(this, "Ошибка", "Не удалось создать путь к шаблонам:\n" + ui->editTemplatesPath->text());
        return;
    }

    if (!QDir().mkpath(ui->editOutputPath->text())) {
        QMessageBox::warning(this, "Ошибка", "Не удалось создать путь для сохранения:\n" + ui->editOutputPath->text());
        return;
    }

    Settings *settings = Settings::instance();
    settings->setDatabasePath(ui->editDatabasePath->text());
    settings->setTemplatesPath(ui->editTemplatesPath->text());
    settings->setClaimsOutputPath(ui->editOutputPath->text());
    settings->setDefaultTemplate(ui->editDefaultTemplate->text());
    settings->setCompanyName(ui->editCompanyName->text());
    settings->setCompanySignature(ui->editCompanySignature->text());

    settings->save();

    QDialog::accept();
}