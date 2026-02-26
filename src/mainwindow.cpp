#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include "database.h"
#include "settings.h"
#include "docxreplacer.h"
#include "claim.h"
#include "settingsdialog.h"

#include <QMessageBox>
#include <QFileDialog>
#include <QDate>
#include <QDebug>
#include <QTableWidgetItem>
#include <QDesktopServices>
#include <QJsonArray>
#include <QJsonObject>
#include <QSqlError>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , m_database(new Database(this))
    , m_settings(Settings::instance())
{
    ui->setupUi(this);

    // Устанавливаем текущую дату
    ui->editClaimDate->setDate(QDate::currentDate());

    // Настраиваем базу данных
    setupDatabase();

    // Настраиваем соединения
    setupConnections();

    // Загружаем данные
    loadContractors();
    loadClaims();
    loadTemplatesTable();

    // Скрываем колонку ID в таблицах
    ui->tableContractors->hideColumn(0);
    ui->tableClaims->hideColumn(0);
    ui->tableTemplates->hideColumn(0);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::setupDatabase()
{
    if (!m_database->connect()) {
        QMessageBox::critical(this, "Ошибка",
            "Не удалось подключиться к базе данных!\n"
            "Проверьте настройки и права доступа.");
    }

//     QSqlQuery checkQuery(m_database->m_db);
//     checkQuery.exec("SELECT COUNT(*) FROM contractors");
//     if (checkQuery.next() && checkQuery.value(0).toInt() == 0) {
//         QSqlQuery insertQuery(m_database->m_db);
//         insertQuery.exec(R"(
//         INSERT INTO contractors (name, inn, ogrn, address)
//         VALUES ('ООО "Ромашка"', '1234567890', '1234567890123', 'г. Москва, ул. Ленина, д. 1')
//     )");
//         qDebug() << "Тестовый контрагент добавлен автоматически";
//     }
}

void MainWindow::setupConnections()
{
    connect(ui->tableDocuments, &QTableWidget::itemChanged,
            this, &MainWindow::updateTotalAmount);
    // Подключаем действие "Настройки"
    connect(ui->actionSettings, &QAction::triggered, this, &MainWindow::on_actionSettings_triggered);
}

void MainWindow::loadContractors()
{
    auto query = m_database->getContractors();

    if (!query.isActive()) {
        qWarning() << "Query failed:" << query.lastError().text();
        return;
    }

    ui->tableContractors->clearContents();
    ui->tableContractors->setRowCount(0);
    ui->comboContractor->clear();

    int row = 0;
    while (query.next()) {
        qDebug() << "Loading contractor:" << query.value(1).toString(); // отладка

        ui->tableContractors->insertRow(row);

        QTableWidgetItem *idItem = new QTableWidgetItem(QString::number(query.value(0).toInt()));
        ui->tableContractors->setItem(row, 0, idItem);

        QString name = query.value(1).toString();
        QTableWidgetItem *nameItem = new QTableWidgetItem(name);
        ui->tableContractors->setItem(row, 1, nameItem);

        QTableWidgetItem *innItem = new QTableWidgetItem(query.value(2).toString());
        ui->tableContractors->setItem(row, 2, innItem);

        QTableWidgetItem *ogrnItem = new QTableWidgetItem(query.value(3).toString());
        ui->tableContractors->setItem(row, 3, ogrnItem);

        QTableWidgetItem *addressItem = new QTableWidgetItem(query.value(4).toString());
        ui->tableContractors->setItem(row, 4, addressItem);

        ui->comboContractor->addItem(name, query.value(0).toInt());
        row++;
    }

    if (row == 0) {
        qDebug() << "No contractors found in database.";
    }
}

void MainWindow::loadClaims() {
    auto query = m_database->getClaims();

    ui->tableClaims->clearContents();
    ui->tableClaims->setRowCount(0);

    int row = 0;
    while (query.next()) {
        ui->tableClaims->insertRow(row);

        QTableWidgetItem *idItem = new QTableWidgetItem(QString::number(query.value(0).toInt()));
        ui->tableClaims->setItem(row, 0, idItem);

        int contractorId = query.value(1).toInt();
        auto contractorQuery = m_database->getContractor(contractorId);
        QString contractorName = "";
        if (contractorQuery.next()) {
            contractorName = contractorQuery.value(1).toString();
        }

        QTableWidgetItem *contractorItem = new QTableWidgetItem(contractorName);
        ui->tableClaims->setItem(row, 1, contractorItem);

        QTableWidgetItem *claimNumberItem = new QTableWidgetItem(query.value(2).toString());
        ui->tableClaims->setItem(row, 2, claimNumberItem);

        QTableWidgetItem *dateItem = new QTableWidgetItem(query.value(3).toDate().toString("dd.MM.yyyy"));
        ui->tableClaims->setItem(row, 3, dateItem);

        double totalAmount = 0.0;
        QString jsonStr = query.value(4).toString();
        QJsonDocument doc = QJsonDocument::fromJson(jsonStr.toUtf8());
        if (doc.isArray()) {
            QJsonArray array = doc.array();
            for (const auto &item : array) {
                if (item.isObject()) {
                    totalAmount += item.toObject()["amount"].toDouble();
                }
            }
        }

        QTableWidgetItem *amountItem = new QTableWidgetItem(QString::number(totalAmount, 'f', 2));
        amountItem->setTextAlignment(Qt::AlignRight | Qt::AlignVCenter);
        ui->tableClaims->setItem(row, 4, amountItem);

        row++;
    }
}

void MainWindow::clearClaimForm()
{
    ui->editClaimNumber->clear();
    ui->comboContractor->setCurrentIndex(-1);
    ui->editClaimDate->setDate(QDate::currentDate());

    // Очищаем таблицу документов
    ui->tableDocuments->setRowCount(0);
    ui->tableDocuments->insertRow(0);  // при необходимости — добавляем пустую строку
    updateTotalAmount();  // обновляем сумму (должна стать 0)
}

void MainWindow::loadTemplatesTable()
{
    auto query = m_database->getTemplates();

    ui->tableTemplates->clearContents();
    ui->tableTemplates->setRowCount(0);

    int row = 0;
    while (query.next()) {
        ui->tableTemplates->insertRow(row);

        QTableWidgetItem *idItem = new QTableWidgetItem(QString::number(query.value(0).toInt()));
        ui->tableTemplates->setItem(row, 0, idItem);

        QTableWidgetItem *nameItem = new QTableWidgetItem(query.value(1).toString());
        ui->tableTemplates->setItem(row, 1, nameItem);

        QTableWidgetItem *pathItem = new QTableWidgetItem(query.value(2).toString());
        ui->tableTemplates->setItem(row, 2, pathItem);

        QString filePath = query.value(2).toString();
        QFileInfo fileInfo(filePath);

        QString type = fileInfo.suffix().toUpper();
        QTableWidgetItem *typeItem = new QTableWidgetItem(type);
        ui->tableTemplates->setItem(row, 3, typeItem);

        QString dateStr = fileInfo.exists() ?
            fileInfo.lastModified().toString("dd.MM.yyyy HH:mm") : "Файл не найден";
        QTableWidgetItem *dateItem = new QTableWidgetItem(dateStr);
        ui->tableTemplates->setItem(row, 4, dateItem);

        row++;
    }
}

void MainWindow::on_btnCreateClaim_clicked()
{
    if (ui->comboContractor->currentIndex() < 0) {
        QMessageBox::warning(this, "Внимание", "Выберите контрагента!");
        return;
    }

    QString claimNumber = ui->editClaimNumber->text().trimmed();
    if (claimNumber.isEmpty()) {
        QMessageBox::warning(this, "Внимание", "Введите номер претензии!");
        return;
    }

    if (ui->tableDocuments->rowCount() == 0) {
        QMessageBox::warning(this, "Внимание", "Добавьте хотя бы один документ!");
        return;
    }

    // --- Подготовка документов ---
    QList<Document> documents;
    double totalAmount = 0.0;

    for (int row = 0; row < ui->tableDocuments->rowCount(); ++row) {
        QString docNumber = ui->tableDocuments->item(row, 0)->text().trimmed();
        QString amountStr = ui->tableDocuments->item(row, 1)->text().trimmed();

        if (docNumber.isEmpty() || amountStr.isEmpty()) {
            QMessageBox::warning(this, "Внимание",
                "Заполните номер и сумму для всех документов!");
            return;
        }

        bool ok;
        double amount = amountStr.toDouble(&ok);
        if (!ok || amount <= 0) {
            QMessageBox::warning(this, "Внимание",
                QString("Некорректная сумма в строке %1").arg(row + 1));
            return;
        }

        Document doc;
        doc.number = docNumber;
        doc.amount = amount;
        doc.date = QDate::currentDate();
        documents.append(doc);
        totalAmount += amount;
    }

    // --- Пути и шаблон ---
    QString defaultTemplateName = m_settings->getDefaultTemplate();
    QString templatesPath = m_settings->getTemplatesPath();
    QString templatePath = templatesPath + "/" + defaultTemplateName;

    if (!QFile::exists(templatePath)) {
        QMessageBox::warning(this, "Ошибка", "Шаблон не найден:\n" + templatePath);
        return;
    }

    QString outputPath = m_settings->getClaimsOutputPath() + "/Претензия_" + claimNumber + ".docx";

    // --- Замены ---
    QHash<QString, QString> placeholders = {
        {"{claim_number}", claimNumber},
        {"{claim_date}", ui->editClaimDate->date().toString("dd.MM.yyyy")},
        {"{total_amount}", QString::number(totalAmount, 'f', 2)},
        {"{documents_table}", generateHtmlTable(documents)}
    };

    // --- Генерация .docx ---
    DocxReplacer replacer;
    if (replacer.replaceInDocx(templatePath, placeholders, outputPath)) {
        // Сохраняем в БД
        QJsonArray docsArray;
        for (const auto &doc : documents) {
            docsArray.append(doc.toJson());
        }
        QJsonDocument doc(docsArray);
        QString documentsJson = doc.toJson(QJsonDocument::Compact);

        int contractorId = ui->comboContractor->currentData().toInt();
        QDate date = ui->editClaimDate->date();

        if (m_database->addClaim(contractorId, claimNumber, date, documentsJson)) {
            QMessageBox::information(this, "Успех",
                QString("Претензия создана!\n\nСохранено в:\n%1").arg(outputPath));
            clearClaimForm();
            loadClaims();
            QDesktopServices::openUrl(QUrl::fromLocalFile(m_settings->getClaimsOutputPath()));
        } else {
            QMessageBox::warning(this, "Ошибка", "Претензия создана, но не сохранена в БД.");
        }
    } else {
        QMessageBox::critical(this, "Ошибка", "Не удалось сгенерировать документ.");
    }
}

QString MainWindow::generateHtmlTable(const QList<Document> &documents)
{
    QString table = "<table border='1' cellpadding='5' style='border-collapse: collapse; width: 100%;'>"
                    "<tr><th style='border: 1px solid #000; padding: 8px;'>№ документа</th>"
                    "<th style='border: 1px solid #000; padding: 8px;'>Дата</th>"
                    "<th style='border: 1px solid #000; padding: 8px;'>Сумма</th></tr>";

    for (const auto &doc : documents) {
        table += QString("<tr>"
                         "<td style='border: 1px solid #000; padding: 8px;'>%1</td>"
                         "<td style='border: 1px solid #000; padding: 8px;'>%2</td>"
                         "<td style='border: 1px solid #000; padding: 8px; text-align: right;'>%3</td>"
                         "</tr>")
                     .arg(doc.number)
                     .arg(doc.date.toString("dd.MM.yyyy"))
                     .arg(QString::number(doc.amount, 'f', 2));
    }

    table += "</table>";
    return table;
}

void MainWindow::updateTotalAmount()
{
    double total = 0.0;
    for (int row = 0; row < ui->tableDocuments->rowCount(); ++row) {
        QTableWidgetItem *item = ui->tableDocuments->item(row, 1); // сумма в колонке 1
        if (item && !item->text().isEmpty()) {
            bool ok;
            double amount = item->text().toDouble(&ok);
            if (ok) {
                total += amount;
            }
        }
    }
    // Можно вывести в статусбар или отдельное поле, если есть
    // Например: ui->labelTotalAmount->setText(QString::number(total, 'f', 2));
}

void MainWindow::on_actionSettings_triggered()
{
    SettingsDialog dialog(this);
    if (dialog.exec() == QDialog::Accepted) {
        // Настройки уже сохранены внутри SettingsDialog::accept()
        qDebug() << "Настройки обновлены";
    }
}

void MainWindow::on_btnSettings_clicked()
{
    SettingsDialog dialog(this);
    if (dialog.exec() == QDialog::Accepted) {
        qDebug() << "Настройки обновлены";
        loadClaims();  // обновить список после изменения путей
    }
}

void MainWindow::on_btnTestDb_clicked()
{
    // Проверим, есть ли уже контрагенты
    auto query = m_database->getContractors();
    if (query.next()) {
        QMessageBox::information(this, "База не пуста", "В базе уже есть данные.");
        return;
    }

    // Используем публичный метод
    QSqlQuery q(m_database->getDatabase());

    bool ok = q.exec(R"(
        INSERT INTO contractors (name, inn, ogrn, address)
        VALUES ('ООО "Ромашка"', '1234567890', '1234567890123', 'г. Москва, ул. Ленина, д. 1')
    )");

    if (ok) {
        QMessageBox::information(this, "Готово", "Тестовый контрагент добавлен!");
        loadContractors();
    } else {
        QMessageBox::warning(this, "Ошибка", "Не удалось добавить тестовые данные:\n" + q.lastError().text());
    }
}