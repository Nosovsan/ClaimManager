#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QList>
#include "document.h"

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class Database;
class Settings;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void on_btnCreateClaim_clicked();
    void on_actionSettings_triggered();
    void on_btnSettings_clicked();

    void on_btnTestDb_clicked();

    // void on_btnTest_clicked();

private:
    void setupDatabase();
    void setupConnections();
    void loadContractors();
    void loadClaims();
    void loadTemplatesTable();
    void updateTotalAmount();

    // Новый метод
    QString generateHtmlTable(const QList<Document> &documents);

    void clearClaimForm();

    Ui::MainWindow *ui;
    Database *m_database;
    Settings *m_settings;
};

#endif // MAINWINDOW_H