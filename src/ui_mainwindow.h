/********************************************************************************
** Form generated from reading UI file 'mainwindow.ui'
**
** Created by: Qt User Interface Compiler version 6.10.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MAINWINDOW_H
#define UI_MAINWINDOW_H

#include <QtCore/QVariant>
#include <QtGui/QAction>
#include <QtWidgets/QApplication>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QDateEdit>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QGroupBox>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QMenu>
#include <QtWidgets/QMenuBar>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QTabWidget>
#include <QtWidgets/QTableWidget>
#include <QtWidgets/QTextEdit>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_MainWindow
{
public:
    QAction *actionNewClaim;
    QAction *actionExit;
    QAction *actionAbout;
    QWidget *centralwidget;
    QVBoxLayout *verticalLayout;
    QTabWidget *tabWidget;
    QWidget *tabClaims;
    QVBoxLayout *verticalLayout_2;
    QGroupBox *groupBox;
    QGridLayout *gridLayout;
    QLabel *label;
    QComboBox *comboContractor;
    QLabel *label_2;
    QLineEdit *editClaimNumber;
    QLabel *label_3;
    QDateEdit *editClaimDate;
    QGroupBox *groupBox_2;
    QVBoxLayout *verticalLayout_3;
    QTableWidget *tableDocuments;
    QHBoxLayout *horizontalLayout;
    QPushButton *btnAddDocument;
    QPushButton *btnRemoveDocument;
    QHBoxLayout *horizontalLayout_2;
    QLabel *labelTotal;
    QSpacerItem *horizontalSpacer;
    QPushButton *btnCreateClaim;
    QPushButton *btnPrintClaim;
    QGroupBox *groupBox_3;
    QVBoxLayout *verticalLayout_4;
    QTableWidget *tableClaims;
    QHBoxLayout *horizontalLayout_3;
    QPushButton *btnRefreshClaims;
    QPushButton *btnDeleteClaim;
    QWidget *tabContractors;
    QVBoxLayout *verticalLayout_5;
    QGroupBox *groupBox_4;
    QGridLayout *gridLayout_2;
    QLabel *label_4;
    QLineEdit *editContractorName;
    QLabel *label_5;
    QLineEdit *editContractorINN;
    QLabel *label_6;
    QLineEdit *editContractorOGRN;
    QLabel *label_7;
    QTextEdit *editContractorAddress;
    QHBoxLayout *horizontalLayout_4;
    QPushButton *btnAddContractor;
    QPushButton *btnUpdateContractor;
    QPushButton *btnDeleteContractor;
    QPushButton *btnClearContractor;
    QGroupBox *groupBox_5;
    QVBoxLayout *verticalLayout_6;
    QTableWidget *tableContractors;
    QHBoxLayout *horizontalLayout_5;
    QPushButton *btnRefreshContractors;
    QWidget *tabTemplates;
    QVBoxLayout *verticalLayout_7;
    QGroupBox *groupBox_6;
    QGridLayout *gridLayout_3;
    QLabel *label_8;
    QLineEdit *editTemplateName;
    QLabel *label_9;
    QLineEdit *editTemplatePath;
    QPushButton *btnBrowseTemplate;
    QHBoxLayout *horizontalLayout_6;
    QPushButton *btnAddTemplate;
    QPushButton *btnDeleteTemplate;
    QPushButton *btnEditTemplate;
    QGroupBox *groupBox_7;
    QVBoxLayout *verticalLayout_8;
    QTableWidget *tableTemplates;
    QMenuBar *menubar;
    QMenu *menu;
    QMenu *menu_2;
    QStatusBar *statusbar;

    void setupUi(QMainWindow *MainWindow)
    {
        if (MainWindow->objectName().isEmpty())
            MainWindow->setObjectName("MainWindow");
        MainWindow->resize(1200, 800);
        actionNewClaim = new QAction(MainWindow);
        actionNewClaim->setObjectName("actionNewClaim");
        actionExit = new QAction(MainWindow);
        actionExit->setObjectName("actionExit");
        actionAbout = new QAction(MainWindow);
        actionAbout->setObjectName("actionAbout");
        centralwidget = new QWidget(MainWindow);
        centralwidget->setObjectName("centralwidget");
        verticalLayout = new QVBoxLayout(centralwidget);
        verticalLayout->setObjectName("verticalLayout");
        tabWidget = new QTabWidget(centralwidget);
        tabWidget->setObjectName("tabWidget");
        tabClaims = new QWidget();
        tabClaims->setObjectName("tabClaims");
        verticalLayout_2 = new QVBoxLayout(tabClaims);
        verticalLayout_2->setObjectName("verticalLayout_2");
        groupBox = new QGroupBox(tabClaims);
        groupBox->setObjectName("groupBox");
        gridLayout = new QGridLayout(groupBox);
        gridLayout->setObjectName("gridLayout");
        label = new QLabel(groupBox);
        label->setObjectName("label");

        gridLayout->addWidget(label, 0, 0, 1, 1);

        comboContractor = new QComboBox(groupBox);
        comboContractor->setObjectName("comboContractor");
        QSizePolicy sizePolicy(QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Fixed);
        sizePolicy.setHorizontalStretch(0);
        sizePolicy.setVerticalStretch(0);
        sizePolicy.setHeightForWidth(comboContractor->sizePolicy().hasHeightForWidth());
        comboContractor->setSizePolicy(sizePolicy);

        gridLayout->addWidget(comboContractor, 0, 1, 1, 1);

        label_2 = new QLabel(groupBox);
        label_2->setObjectName("label_2");

        gridLayout->addWidget(label_2, 1, 0, 1, 1);

        editClaimNumber = new QLineEdit(groupBox);
        editClaimNumber->setObjectName("editClaimNumber");

        gridLayout->addWidget(editClaimNumber, 1, 1, 1, 1);

        label_3 = new QLabel(groupBox);
        label_3->setObjectName("label_3");

        gridLayout->addWidget(label_3, 2, 0, 1, 1);

        editClaimDate = new QDateEdit(groupBox);
        editClaimDate->setObjectName("editClaimDate");

        gridLayout->addWidget(editClaimDate, 2, 1, 1, 1);

        groupBox_2 = new QGroupBox(groupBox);
        groupBox_2->setObjectName("groupBox_2");
        verticalLayout_3 = new QVBoxLayout(groupBox_2);
        verticalLayout_3->setObjectName("verticalLayout_3");
        tableDocuments = new QTableWidget(groupBox_2);
        if (tableDocuments->columnCount() < 2)
            tableDocuments->setColumnCount(2);
        QTableWidgetItem *__qtablewidgetitem = new QTableWidgetItem();
        tableDocuments->setHorizontalHeaderItem(0, __qtablewidgetitem);
        QTableWidgetItem *__qtablewidgetitem1 = new QTableWidgetItem();
        tableDocuments->setHorizontalHeaderItem(1, __qtablewidgetitem1);
        tableDocuments->setObjectName("tableDocuments");

        verticalLayout_3->addWidget(tableDocuments);

        horizontalLayout = new QHBoxLayout();
        horizontalLayout->setObjectName("horizontalLayout");
        btnAddDocument = new QPushButton(groupBox_2);
        btnAddDocument->setObjectName("btnAddDocument");

        horizontalLayout->addWidget(btnAddDocument);

        btnRemoveDocument = new QPushButton(groupBox_2);
        btnRemoveDocument->setObjectName("btnRemoveDocument");

        horizontalLayout->addWidget(btnRemoveDocument);


        verticalLayout_3->addLayout(horizontalLayout);


        gridLayout->addWidget(groupBox_2, 3, 0, 1, 2);

        horizontalLayout_2 = new QHBoxLayout();
        horizontalLayout_2->setObjectName("horizontalLayout_2");
        labelTotal = new QLabel(groupBox);
        labelTotal->setObjectName("labelTotal");

        horizontalLayout_2->addWidget(labelTotal);

        horizontalSpacer = new QSpacerItem(40, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        horizontalLayout_2->addItem(horizontalSpacer);

        btnCreateClaim = new QPushButton(groupBox);
        btnCreateClaim->setObjectName("btnCreateClaim");

        horizontalLayout_2->addWidget(btnCreateClaim);

        btnPrintClaim = new QPushButton(groupBox);
        btnPrintClaim->setObjectName("btnPrintClaim");

        horizontalLayout_2->addWidget(btnPrintClaim);


        gridLayout->addLayout(horizontalLayout_2, 4, 0, 1, 2);


        verticalLayout_2->addWidget(groupBox);

        groupBox_3 = new QGroupBox(tabClaims);
        groupBox_3->setObjectName("groupBox_3");
        verticalLayout_4 = new QVBoxLayout(groupBox_3);
        verticalLayout_4->setObjectName("verticalLayout_4");
        tableClaims = new QTableWidget(groupBox_3);
        if (tableClaims->columnCount() < 5)
            tableClaims->setColumnCount(5);
        QTableWidgetItem *__qtablewidgetitem2 = new QTableWidgetItem();
        tableClaims->setHorizontalHeaderItem(0, __qtablewidgetitem2);
        QTableWidgetItem *__qtablewidgetitem3 = new QTableWidgetItem();
        tableClaims->setHorizontalHeaderItem(1, __qtablewidgetitem3);
        QTableWidgetItem *__qtablewidgetitem4 = new QTableWidgetItem();
        tableClaims->setHorizontalHeaderItem(2, __qtablewidgetitem4);
        QTableWidgetItem *__qtablewidgetitem5 = new QTableWidgetItem();
        tableClaims->setHorizontalHeaderItem(3, __qtablewidgetitem5);
        QTableWidgetItem *__qtablewidgetitem6 = new QTableWidgetItem();
        tableClaims->setHorizontalHeaderItem(4, __qtablewidgetitem6);
        tableClaims->setObjectName("tableClaims");

        verticalLayout_4->addWidget(tableClaims);

        horizontalLayout_3 = new QHBoxLayout();
        horizontalLayout_3->setObjectName("horizontalLayout_3");
        btnRefreshClaims = new QPushButton(groupBox_3);
        btnRefreshClaims->setObjectName("btnRefreshClaims");

        horizontalLayout_3->addWidget(btnRefreshClaims);

        btnDeleteClaim = new QPushButton(groupBox_3);
        btnDeleteClaim->setObjectName("btnDeleteClaim");

        horizontalLayout_3->addWidget(btnDeleteClaim);


        verticalLayout_4->addLayout(horizontalLayout_3);


        verticalLayout_2->addWidget(groupBox_3);

        tabWidget->addTab(tabClaims, QString());
        tabContractors = new QWidget();
        tabContractors->setObjectName("tabContractors");
        verticalLayout_5 = new QVBoxLayout(tabContractors);
        verticalLayout_5->setObjectName("verticalLayout_5");
        groupBox_4 = new QGroupBox(tabContractors);
        groupBox_4->setObjectName("groupBox_4");
        gridLayout_2 = new QGridLayout(groupBox_4);
        gridLayout_2->setObjectName("gridLayout_2");
        label_4 = new QLabel(groupBox_4);
        label_4->setObjectName("label_4");

        gridLayout_2->addWidget(label_4, 0, 0, 1, 1);

        editContractorName = new QLineEdit(groupBox_4);
        editContractorName->setObjectName("editContractorName");

        gridLayout_2->addWidget(editContractorName, 0, 1, 1, 2);

        label_5 = new QLabel(groupBox_4);
        label_5->setObjectName("label_5");

        gridLayout_2->addWidget(label_5, 1, 0, 1, 1);

        editContractorINN = new QLineEdit(groupBox_4);
        editContractorINN->setObjectName("editContractorINN");

        gridLayout_2->addWidget(editContractorINN, 1, 1, 1, 2);

        label_6 = new QLabel(groupBox_4);
        label_6->setObjectName("label_6");

        gridLayout_2->addWidget(label_6, 2, 0, 1, 1);

        editContractorOGRN = new QLineEdit(groupBox_4);
        editContractorOGRN->setObjectName("editContractorOGRN");

        gridLayout_2->addWidget(editContractorOGRN, 2, 1, 1, 2);

        label_7 = new QLabel(groupBox_4);
        label_7->setObjectName("label_7");

        gridLayout_2->addWidget(label_7, 3, 0, 1, 1);

        editContractorAddress = new QTextEdit(groupBox_4);
        editContractorAddress->setObjectName("editContractorAddress");

        gridLayout_2->addWidget(editContractorAddress, 3, 1, 1, 2);

        horizontalLayout_4 = new QHBoxLayout();
        horizontalLayout_4->setObjectName("horizontalLayout_4");
        btnAddContractor = new QPushButton(groupBox_4);
        btnAddContractor->setObjectName("btnAddContractor");

        horizontalLayout_4->addWidget(btnAddContractor);

        btnUpdateContractor = new QPushButton(groupBox_4);
        btnUpdateContractor->setObjectName("btnUpdateContractor");

        horizontalLayout_4->addWidget(btnUpdateContractor);

        btnDeleteContractor = new QPushButton(groupBox_4);
        btnDeleteContractor->setObjectName("btnDeleteContractor");

        horizontalLayout_4->addWidget(btnDeleteContractor);

        btnClearContractor = new QPushButton(groupBox_4);
        btnClearContractor->setObjectName("btnClearContractor");

        horizontalLayout_4->addWidget(btnClearContractor);


        gridLayout_2->addLayout(horizontalLayout_4, 4, 0, 1, 3);


        verticalLayout_5->addWidget(groupBox_4);

        groupBox_5 = new QGroupBox(tabContractors);
        groupBox_5->setObjectName("groupBox_5");
        verticalLayout_6 = new QVBoxLayout(groupBox_5);
        verticalLayout_6->setObjectName("verticalLayout_6");
        tableContractors = new QTableWidget(groupBox_5);
        if (tableContractors->columnCount() < 4)
            tableContractors->setColumnCount(4);
        QTableWidgetItem *__qtablewidgetitem7 = new QTableWidgetItem();
        tableContractors->setHorizontalHeaderItem(0, __qtablewidgetitem7);
        QTableWidgetItem *__qtablewidgetitem8 = new QTableWidgetItem();
        tableContractors->setHorizontalHeaderItem(1, __qtablewidgetitem8);
        QTableWidgetItem *__qtablewidgetitem9 = new QTableWidgetItem();
        tableContractors->setHorizontalHeaderItem(2, __qtablewidgetitem9);
        QTableWidgetItem *__qtablewidgetitem10 = new QTableWidgetItem();
        tableContractors->setHorizontalHeaderItem(3, __qtablewidgetitem10);
        tableContractors->setObjectName("tableContractors");

        verticalLayout_6->addWidget(tableContractors);

        horizontalLayout_5 = new QHBoxLayout();
        horizontalLayout_5->setObjectName("horizontalLayout_5");
        btnRefreshContractors = new QPushButton(groupBox_5);
        btnRefreshContractors->setObjectName("btnRefreshContractors");

        horizontalLayout_5->addWidget(btnRefreshContractors);


        verticalLayout_6->addLayout(horizontalLayout_5);


        verticalLayout_5->addWidget(groupBox_5);

        tabWidget->addTab(tabContractors, QString());
        tabTemplates = new QWidget();
        tabTemplates->setObjectName("tabTemplates");
        verticalLayout_7 = new QVBoxLayout(tabTemplates);
        verticalLayout_7->setObjectName("verticalLayout_7");
        groupBox_6 = new QGroupBox(tabTemplates);
        groupBox_6->setObjectName("groupBox_6");
        gridLayout_3 = new QGridLayout(groupBox_6);
        gridLayout_3->setObjectName("gridLayout_3");
        label_8 = new QLabel(groupBox_6);
        label_8->setObjectName("label_8");

        gridLayout_3->addWidget(label_8, 0, 0, 1, 1);

        editTemplateName = new QLineEdit(groupBox_6);
        editTemplateName->setObjectName("editTemplateName");

        gridLayout_3->addWidget(editTemplateName, 0, 1, 1, 1);

        label_9 = new QLabel(groupBox_6);
        label_9->setObjectName("label_9");

        gridLayout_3->addWidget(label_9, 1, 0, 1, 1);

        editTemplatePath = new QLineEdit(groupBox_6);
        editTemplatePath->setObjectName("editTemplatePath");

        gridLayout_3->addWidget(editTemplatePath, 1, 1, 1, 1);

        btnBrowseTemplate = new QPushButton(groupBox_6);
        btnBrowseTemplate->setObjectName("btnBrowseTemplate");

        gridLayout_3->addWidget(btnBrowseTemplate, 1, 2, 1, 1);

        horizontalLayout_6 = new QHBoxLayout();
        horizontalLayout_6->setObjectName("horizontalLayout_6");
        btnAddTemplate = new QPushButton(groupBox_6);
        btnAddTemplate->setObjectName("btnAddTemplate");

        horizontalLayout_6->addWidget(btnAddTemplate);

        btnDeleteTemplate = new QPushButton(groupBox_6);
        btnDeleteTemplate->setObjectName("btnDeleteTemplate");

        horizontalLayout_6->addWidget(btnDeleteTemplate);

        btnEditTemplate = new QPushButton(groupBox_6);
        btnEditTemplate->setObjectName("btnEditTemplate");

        horizontalLayout_6->addWidget(btnEditTemplate);


        gridLayout_3->addLayout(horizontalLayout_6, 2, 0, 1, 3);


        verticalLayout_7->addWidget(groupBox_6);

        groupBox_7 = new QGroupBox(tabTemplates);
        groupBox_7->setObjectName("groupBox_7");
        verticalLayout_8 = new QVBoxLayout(groupBox_7);
        verticalLayout_8->setObjectName("verticalLayout_8");
        tableTemplates = new QTableWidget(groupBox_7);
        if (tableTemplates->columnCount() < 3)
            tableTemplates->setColumnCount(3);
        QTableWidgetItem *__qtablewidgetitem11 = new QTableWidgetItem();
        tableTemplates->setHorizontalHeaderItem(0, __qtablewidgetitem11);
        QTableWidgetItem *__qtablewidgetitem12 = new QTableWidgetItem();
        tableTemplates->setHorizontalHeaderItem(1, __qtablewidgetitem12);
        QTableWidgetItem *__qtablewidgetitem13 = new QTableWidgetItem();
        tableTemplates->setHorizontalHeaderItem(2, __qtablewidgetitem13);
        tableTemplates->setObjectName("tableTemplates");

        verticalLayout_8->addWidget(tableTemplates);


        verticalLayout_7->addWidget(groupBox_7);

        tabWidget->addTab(tabTemplates, QString());

        verticalLayout->addWidget(tabWidget);

        MainWindow->setCentralWidget(centralwidget);
        menubar = new QMenuBar(MainWindow);
        menubar->setObjectName("menubar");
        menubar->setGeometry(QRect(0, 0, 1200, 22));
        menu = new QMenu(menubar);
        menu->setObjectName("menu");
        menu_2 = new QMenu(menubar);
        menu_2->setObjectName("menu_2");
        MainWindow->setMenuBar(menubar);
        statusbar = new QStatusBar(MainWindow);
        statusbar->setObjectName("statusbar");
        MainWindow->setStatusBar(statusbar);

        menubar->addAction(menu->menuAction());
        menubar->addAction(menu_2->menuAction());
        menu->addAction(actionNewClaim);
        menu->addSeparator();
        menu->addAction(actionExit);
        menu_2->addAction(actionAbout);

        retranslateUi(MainWindow);

        tabWidget->setCurrentIndex(0);


        QMetaObject::connectSlotsByName(MainWindow);
    } // setupUi

    void retranslateUi(QMainWindow *MainWindow)
    {
        MainWindow->setWindowTitle(QCoreApplication::translate("MainWindow", "\320\234\320\265\320\275\320\265\320\264\320\266\320\265\321\200 \320\277\321\200\320\265\321\202\320\265\320\275\320\267\320\270\320\271", nullptr));
        actionNewClaim->setText(QCoreApplication::translate("MainWindow", "\320\235\320\276\320\262\320\260\321\217 \320\277\321\200\320\265\321\202\320\265\320\275\320\267\320\270\321\217", nullptr));
        actionExit->setText(QCoreApplication::translate("MainWindow", "\320\222\321\213\321\205\320\276\320\264", nullptr));
        actionAbout->setText(QCoreApplication::translate("MainWindow", "\320\236 \320\277\321\200\320\276\320\263\321\200\320\260\320\274\320\274\320\265", nullptr));
        groupBox->setTitle(QCoreApplication::translate("MainWindow", "\320\241\320\276\320\267\320\264\320\260\320\275\320\270\320\265 \320\275\320\276\320\262\320\276\320\271 \320\277\321\200\320\265\321\202\320\265\320\275\320\267\320\270\320\270", nullptr));
        label->setText(QCoreApplication::translate("MainWindow", "\320\232\320\276\320\275\321\202\321\200\320\260\320\263\320\265\320\275\321\202:", nullptr));
        label_2->setText(QCoreApplication::translate("MainWindow", "\320\235\320\276\320\274\320\265\321\200 \320\277\321\200\320\265\321\202\320\265\320\275\320\267\320\270\320\270:", nullptr));
        editClaimNumber->setPlaceholderText(QCoreApplication::translate("MainWindow", "\320\237\320\240-2024-001", nullptr));
        label_3->setText(QCoreApplication::translate("MainWindow", "\320\224\320\260\321\202\320\260:", nullptr));
        groupBox_2->setTitle(QCoreApplication::translate("MainWindow", "\320\224\320\276\320\272\321\203\320\274\320\265\320\275\321\202\321\213 \320\267\320\260\320\264\320\276\320\273\320\266\320\265\320\275\320\275\320\276\321\201\321\202\320\270", nullptr));
        QTableWidgetItem *___qtablewidgetitem = tableDocuments->horizontalHeaderItem(0);
        ___qtablewidgetitem->setText(QCoreApplication::translate("MainWindow", "\320\235\320\276\320\274\320\265\321\200 \320\264\320\276\320\272\321\203\320\274\320\265\320\275\321\202\320\260", nullptr));
        QTableWidgetItem *___qtablewidgetitem1 = tableDocuments->horizontalHeaderItem(1);
        ___qtablewidgetitem1->setText(QCoreApplication::translate("MainWindow", "\320\241\321\203\320\274\320\274\320\260 \320\267\320\260\320\264\320\276\320\273\320\266\320\265\320\275\320\275\320\276\321\201\321\202\320\270", nullptr));
        btnAddDocument->setText(QCoreApplication::translate("MainWindow", "\320\224\320\276\320\261\320\260\320\262\320\270\321\202\321\214 \320\264\320\276\320\272\321\203\320\274\320\265\320\275\321\202", nullptr));
        btnRemoveDocument->setText(QCoreApplication::translate("MainWindow", "\320\243\320\264\320\260\320\273\320\270\321\202\321\214 \320\264\320\276\320\272\321\203\320\274\320\265\320\275\321\202", nullptr));
        labelTotal->setText(QCoreApplication::translate("MainWindow", "\320\236\320\261\321\211\320\260\321\217 \321\201\321\203\320\274\320\274\320\260: 0.00 \321\200\321\203\320\261.", nullptr));
        btnCreateClaim->setText(QCoreApplication::translate("MainWindow", "\320\241\320\276\320\267\320\264\320\260\321\202\321\214 \320\277\321\200\320\265\321\202\320\265\320\275\320\267\320\270\321\216", nullptr));
        btnPrintClaim->setText(QCoreApplication::translate("MainWindow", "\320\237\320\265\321\207\320\260\321\202\321\214", nullptr));
        groupBox_3->setTitle(QCoreApplication::translate("MainWindow", "\320\240\320\265\320\265\321\201\321\202\321\200 \320\277\321\200\320\265\321\202\320\265\320\275\320\267\320\270\320\271", nullptr));
        QTableWidgetItem *___qtablewidgetitem2 = tableClaims->horizontalHeaderItem(0);
        ___qtablewidgetitem2->setText(QCoreApplication::translate("MainWindow", "\342\204\226", nullptr));
        QTableWidgetItem *___qtablewidgetitem3 = tableClaims->horizontalHeaderItem(1);
        ___qtablewidgetitem3->setText(QCoreApplication::translate("MainWindow", "\320\232\320\276\320\275\321\202\321\200\320\260\320\263\320\265\320\275\321\202", nullptr));
        QTableWidgetItem *___qtablewidgetitem4 = tableClaims->horizontalHeaderItem(2);
        ___qtablewidgetitem4->setText(QCoreApplication::translate("MainWindow", "\320\235\320\276\320\274\320\265\321\200 \320\277\321\200\320\265\321\202\320\265\320\275\320\267\320\270\320\270", nullptr));
        QTableWidgetItem *___qtablewidgetitem5 = tableClaims->horizontalHeaderItem(3);
        ___qtablewidgetitem5->setText(QCoreApplication::translate("MainWindow", "\320\224\320\260\321\202\320\260", nullptr));
        QTableWidgetItem *___qtablewidgetitem6 = tableClaims->horizontalHeaderItem(4);
        ___qtablewidgetitem6->setText(QCoreApplication::translate("MainWindow", "\320\241\321\203\320\274\320\274\320\260", nullptr));
        btnRefreshClaims->setText(QCoreApplication::translate("MainWindow", "\320\236\320\261\320\275\320\276\320\262\320\270\321\202\321\214", nullptr));
        btnDeleteClaim->setText(QCoreApplication::translate("MainWindow", "\320\243\320\264\320\260\320\273\320\270\321\202\321\214 \320\262\321\213\320\261\321\200\320\260\320\275\320\275\321\203\321\216", nullptr));
        tabWidget->setTabText(tabWidget->indexOf(tabClaims), QCoreApplication::translate("MainWindow", "\320\237\321\200\320\265\321\202\320\265\320\275\320\267\320\270\320\270", nullptr));
        groupBox_4->setTitle(QCoreApplication::translate("MainWindow", "\320\224\320\260\320\275\320\275\321\213\320\265 \320\272\320\276\320\275\321\202\321\200\320\260\320\263\320\265\320\275\321\202\320\260", nullptr));
        label_4->setText(QCoreApplication::translate("MainWindow", "\320\235\320\260\320\270\320\274\320\265\320\275\320\276\320\262\320\260\320\275\320\270\320\265:", nullptr));
        editContractorName->setPlaceholderText(QCoreApplication::translate("MainWindow", "\320\236\320\236\320\236 \"\320\240\320\276\320\274\320\260\321\210\320\272\320\260\"", nullptr));
        label_5->setText(QCoreApplication::translate("MainWindow", "\320\230\320\235\320\235:", nullptr));
        editContractorINN->setPlaceholderText(QCoreApplication::translate("MainWindow", "1234567890", nullptr));
        label_6->setText(QCoreApplication::translate("MainWindow", "\320\236\320\223\320\240\320\235:", nullptr));
        editContractorOGRN->setPlaceholderText(QCoreApplication::translate("MainWindow", "1234567890123", nullptr));
        label_7->setText(QCoreApplication::translate("MainWindow", "\320\220\320\264\321\200\320\265\321\201:", nullptr));
        btnAddContractor->setText(QCoreApplication::translate("MainWindow", "\320\224\320\276\320\261\320\260\320\262\320\270\321\202\321\214", nullptr));
        btnUpdateContractor->setText(QCoreApplication::translate("MainWindow", "\320\236\320\261\320\275\320\276\320\262\320\270\321\202\321\214", nullptr));
        btnDeleteContractor->setText(QCoreApplication::translate("MainWindow", "\320\243\320\264\320\260\320\273\320\270\321\202\321\214", nullptr));
        btnClearContractor->setText(QCoreApplication::translate("MainWindow", "\320\236\321\207\320\270\321\201\321\202\320\270\321\202\321\214", nullptr));
        groupBox_5->setTitle(QCoreApplication::translate("MainWindow", "\320\240\320\265\320\265\321\201\321\202\321\200 \320\272\320\276\320\275\321\202\321\200\320\260\320\263\320\265\320\275\321\202\320\276\320\262", nullptr));
        QTableWidgetItem *___qtablewidgetitem7 = tableContractors->horizontalHeaderItem(0);
        ___qtablewidgetitem7->setText(QCoreApplication::translate("MainWindow", "\320\235\320\260\320\270\320\274\320\265\320\275\320\276\320\262\320\260\320\275\320\270\320\265", nullptr));
        QTableWidgetItem *___qtablewidgetitem8 = tableContractors->horizontalHeaderItem(1);
        ___qtablewidgetitem8->setText(QCoreApplication::translate("MainWindow", "\320\230\320\235\320\235", nullptr));
        QTableWidgetItem *___qtablewidgetitem9 = tableContractors->horizontalHeaderItem(2);
        ___qtablewidgetitem9->setText(QCoreApplication::translate("MainWindow", "\320\236\320\223\320\240\320\235", nullptr));
        QTableWidgetItem *___qtablewidgetitem10 = tableContractors->horizontalHeaderItem(3);
        ___qtablewidgetitem10->setText(QCoreApplication::translate("MainWindow", "\320\220\320\264\321\200\320\265\321\201", nullptr));
        btnRefreshContractors->setText(QCoreApplication::translate("MainWindow", "\320\236\320\261\320\275\320\276\320\262\320\270\321\202\321\214 \321\201\320\277\320\270\321\201\320\276\320\272", nullptr));
        tabWidget->setTabText(tabWidget->indexOf(tabContractors), QCoreApplication::translate("MainWindow", "\320\232\320\276\320\275\321\202\321\200\320\260\320\263\320\265\320\275\321\202\321\213", nullptr));
        groupBox_6->setTitle(QCoreApplication::translate("MainWindow", "\320\243\320\277\321\200\320\260\320\262\320\273\320\265\320\275\320\270\320\265 \321\210\320\260\320\261\320\273\320\276\320\275\320\260\320\274\320\270", nullptr));
        label_8->setText(QCoreApplication::translate("MainWindow", "\320\235\320\260\320\267\320\262\320\260\320\275\320\270\320\265 \321\210\320\260\320\261\320\273\320\276\320\275\320\260:", nullptr));
        editTemplateName->setPlaceholderText(QCoreApplication::translate("MainWindow", "\320\237\321\200\320\265\321\202\320\265\320\275\320\267\320\270\321\217 \320\277\320\276 \320\267\320\260\320\264\320\276\320\273\320\266\320\265\320\275\320\275\320\276\321\201\321\202\320\270", nullptr));
        label_9->setText(QCoreApplication::translate("MainWindow", "\320\244\320\260\320\271\320\273 \321\210\320\260\320\261\320\273\320\276\320\275\320\260:", nullptr));
        btnBrowseTemplate->setText(QCoreApplication::translate("MainWindow", "\320\236\320\261\320\267\320\276\321\200...", nullptr));
        btnAddTemplate->setText(QCoreApplication::translate("MainWindow", "\320\224\320\276\320\261\320\260\320\262\320\270\321\202\321\214 \321\210\320\260\320\261\320\273\320\276\320\275", nullptr));
        btnDeleteTemplate->setText(QCoreApplication::translate("MainWindow", "\320\243\320\264\320\260\320\273\320\270\321\202\321\214 \321\210\320\260\320\261\320\273\320\276\320\275", nullptr));
        btnEditTemplate->setText(QCoreApplication::translate("MainWindow", "\320\240\320\265\320\264\320\260\320\272\321\202\320\270\321\200\320\276\320\262\320\260\321\202\321\214 \321\210\320\260\320\261\320\273\320\276\320\275", nullptr));
        groupBox_7->setTitle(QCoreApplication::translate("MainWindow", "\320\241\320\277\320\270\321\201\320\276\320\272 \321\210\320\260\320\261\320\273\320\276\320\275\320\276\320\262", nullptr));
        QTableWidgetItem *___qtablewidgetitem11 = tableTemplates->horizontalHeaderItem(0);
        ___qtablewidgetitem11->setText(QCoreApplication::translate("MainWindow", "\320\235\320\260\320\267\320\262\320\260\320\275\320\270\320\265", nullptr));
        QTableWidgetItem *___qtablewidgetitem12 = tableTemplates->horizontalHeaderItem(1);
        ___qtablewidgetitem12->setText(QCoreApplication::translate("MainWindow", "\320\244\320\260\320\271\320\273", nullptr));
        QTableWidgetItem *___qtablewidgetitem13 = tableTemplates->horizontalHeaderItem(2);
        ___qtablewidgetitem13->setText(QCoreApplication::translate("MainWindow", "\320\224\320\260\321\202\320\260 \320\270\320\267\320\274\320\265\320\275\320\265\320\275\320\270\321\217", nullptr));
        tabWidget->setTabText(tabWidget->indexOf(tabTemplates), QCoreApplication::translate("MainWindow", "\320\250\320\260\320\261\320\273\320\276\320\275\321\213 \320\264\320\276\320\272\321\203\320\274\320\265\320\275\321\202\320\276\320\262", nullptr));
        menu->setTitle(QCoreApplication::translate("MainWindow", "\320\244\320\260\320\271\320\273", nullptr));
        menu_2->setTitle(QCoreApplication::translate("MainWindow", "\320\241\320\277\321\200\320\260\320\262\320\272\320\260", nullptr));
    } // retranslateUi

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAINWINDOW_H
