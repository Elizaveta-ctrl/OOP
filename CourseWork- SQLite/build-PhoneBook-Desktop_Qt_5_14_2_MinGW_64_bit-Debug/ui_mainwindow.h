/********************************************************************************
** Form generated from reading UI file 'mainwindow.ui'
**
** Created by: Qt User Interface Compiler version 5.14.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MAINWINDOW_H
#define UI_MAINWINDOW_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QDateEdit>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QGroupBox>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QListWidget>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QMenuBar>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QTableView>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_MainWindow
{
public:
    QWidget *centralwidget;
    QWidget *centralwidget_2;
    QWidget *centralwidget_5;
    QVBoxLayout *verticalLayout_3;
    QHBoxLayout *searchLayout_3;
    QLabel *labelSearch_3;
    QLineEdit *searchEdit_3;
    QPushButton *searchButton_3;
    QPushButton *clearButton_3;
    QLabel *labelSortInfo_2;
    QTableView *tableView_3;
    QGroupBox *contactGroupBox;
    QGridLayout *gridLayout;
    QVBoxLayout *verticalLayoutPhones;
    QListWidget *phoneListWidget;
    QHBoxLayout *horizontalLayoutPhoneButtons;
    QPushButton *addPhoneButton;
    QPushButton *removePhoneButton;
    QLabel *labelAddress;
    QLineEdit *emailEdit;
    QLabel *labelPhones;
    QLineEdit *addressEdit;
    QLabel *labelMiddleName;
    QLabel *labelFirstName;
    QLineEdit *middleNameEdit;
    QLineEdit *lastNameEdit;
    QLabel *labelLastName;
    QLabel *labelBirthDate;
    QLineEdit *firstNameEdit;
    QLabel *labelEmail;
    QDateEdit *dateEdit;
    QHBoxLayout *horizontalLayoutButtons;
    QPushButton *addButton;
    QPushButton *editButton;
    QPushButton *deleteButton;
    QSpacerItem *horizontalSpacer;
    QStatusBar *statusbar_2;
    QStatusBar *statusbar_3;
    QMenuBar *menubar;
    QStatusBar *statusbar;

    void setupUi(QMainWindow *MainWindow)
    {
        if (MainWindow->objectName().isEmpty())
            MainWindow->setObjectName(QString::fromUtf8("MainWindow"));
        MainWindow->resize(1843, 1570);
        centralwidget = new QWidget(MainWindow);
        centralwidget->setObjectName(QString::fromUtf8("centralwidget"));
        centralwidget_2 = new QWidget(centralwidget);
        centralwidget_2->setObjectName(QString::fromUtf8("centralwidget_2"));
        centralwidget_2->setGeometry(QRect(10, 20, 1541, 1391));
        centralwidget_5 = new QWidget(centralwidget_2);
        centralwidget_5->setObjectName(QString::fromUtf8("centralwidget_5"));
        centralwidget_5->setGeometry(QRect(20, 10, 1360, 1371));
        QFont font;
        font.setBold(true);
        font.setItalic(true);
        font.setWeight(75);
        centralwidget_5->setFont(font);
        verticalLayout_3 = new QVBoxLayout(centralwidget_5);
        verticalLayout_3->setObjectName(QString::fromUtf8("verticalLayout_3"));
        verticalLayout_3->setContentsMargins(0, 0, 0, 0);
        searchLayout_3 = new QHBoxLayout();
        searchLayout_3->setObjectName(QString::fromUtf8("searchLayout_3"));
        labelSearch_3 = new QLabel(centralwidget_5);
        labelSearch_3->setObjectName(QString::fromUtf8("labelSearch_3"));
        labelSearch_3->setFont(font);

        searchLayout_3->addWidget(labelSearch_3);

        searchEdit_3 = new QLineEdit(centralwidget_5);
        searchEdit_3->setObjectName(QString::fromUtf8("searchEdit_3"));
        searchEdit_3->setFont(font);

        searchLayout_3->addWidget(searchEdit_3);

        searchButton_3 = new QPushButton(centralwidget_5);
        searchButton_3->setObjectName(QString::fromUtf8("searchButton_3"));
        searchButton_3->setFont(font);

        searchLayout_3->addWidget(searchButton_3);

        clearButton_3 = new QPushButton(centralwidget_5);
        clearButton_3->setObjectName(QString::fromUtf8("clearButton_3"));
        clearButton_3->setFont(font);

        searchLayout_3->addWidget(clearButton_3);


        verticalLayout_3->addLayout(searchLayout_3);

        labelSortInfo_2 = new QLabel(centralwidget_5);
        labelSortInfo_2->setObjectName(QString::fromUtf8("labelSortInfo_2"));
        labelSortInfo_2->setFont(font);
        labelSortInfo_2->setAlignment(Qt::AlignCenter);

        verticalLayout_3->addWidget(labelSortInfo_2);

        tableView_3 = new QTableView(centralwidget_5);
        tableView_3->setObjectName(QString::fromUtf8("tableView_3"));
        tableView_3->setFont(font);
        tableView_3->setSortingEnabled(true);

        verticalLayout_3->addWidget(tableView_3);

        contactGroupBox = new QGroupBox(centralwidget_5);
        contactGroupBox->setObjectName(QString::fromUtf8("contactGroupBox"));
        contactGroupBox->setFont(font);
        gridLayout = new QGridLayout(contactGroupBox);
        gridLayout->setObjectName(QString::fromUtf8("gridLayout"));
        verticalLayoutPhones = new QVBoxLayout();
        verticalLayoutPhones->setObjectName(QString::fromUtf8("verticalLayoutPhones"));
        phoneListWidget = new QListWidget(contactGroupBox);
        phoneListWidget->setObjectName(QString::fromUtf8("phoneListWidget"));
        phoneListWidget->setFont(font);

        verticalLayoutPhones->addWidget(phoneListWidget);

        horizontalLayoutPhoneButtons = new QHBoxLayout();
        horizontalLayoutPhoneButtons->setObjectName(QString::fromUtf8("horizontalLayoutPhoneButtons"));
        addPhoneButton = new QPushButton(contactGroupBox);
        addPhoneButton->setObjectName(QString::fromUtf8("addPhoneButton"));
        addPhoneButton->setFont(font);

        horizontalLayoutPhoneButtons->addWidget(addPhoneButton);

        removePhoneButton = new QPushButton(contactGroupBox);
        removePhoneButton->setObjectName(QString::fromUtf8("removePhoneButton"));
        removePhoneButton->setFont(font);

        horizontalLayoutPhoneButtons->addWidget(removePhoneButton);


        verticalLayoutPhones->addLayout(horizontalLayoutPhoneButtons);


        gridLayout->addLayout(verticalLayoutPhones, 6, 1, 1, 1);

        labelAddress = new QLabel(contactGroupBox);
        labelAddress->setObjectName(QString::fromUtf8("labelAddress"));
        labelAddress->setFont(font);

        gridLayout->addWidget(labelAddress, 5, 0, 1, 1);

        emailEdit = new QLineEdit(contactGroupBox);
        emailEdit->setObjectName(QString::fromUtf8("emailEdit"));
        emailEdit->setFont(font);

        gridLayout->addWidget(emailEdit, 4, 1, 1, 1);

        labelPhones = new QLabel(contactGroupBox);
        labelPhones->setObjectName(QString::fromUtf8("labelPhones"));
        QFont font1;
        font1.setFamily(QString::fromUtf8("Rockwell"));
        font1.setPointSize(10);
        font1.setBold(true);
        font1.setItalic(true);
        font1.setWeight(75);
        labelPhones->setFont(font1);
        labelPhones->setFrameShape(QFrame::NoFrame);
        labelPhones->setFrameShadow(QFrame::Plain);
        labelPhones->setMidLineWidth(-1);
        labelPhones->setTextFormat(Qt::PlainText);

        gridLayout->addWidget(labelPhones, 6, 0, 1, 1);

        addressEdit = new QLineEdit(contactGroupBox);
        addressEdit->setObjectName(QString::fromUtf8("addressEdit"));
        addressEdit->setFont(font);

        gridLayout->addWidget(addressEdit, 5, 1, 1, 1);

        labelMiddleName = new QLabel(contactGroupBox);
        labelMiddleName->setObjectName(QString::fromUtf8("labelMiddleName"));
        labelMiddleName->setFont(font);

        gridLayout->addWidget(labelMiddleName, 2, 0, 1, 1);

        labelFirstName = new QLabel(contactGroupBox);
        labelFirstName->setObjectName(QString::fromUtf8("labelFirstName"));
        labelFirstName->setFont(font);

        gridLayout->addWidget(labelFirstName, 0, 0, 1, 1);

        middleNameEdit = new QLineEdit(contactGroupBox);
        middleNameEdit->setObjectName(QString::fromUtf8("middleNameEdit"));
        middleNameEdit->setFont(font);

        gridLayout->addWidget(middleNameEdit, 2, 1, 1, 1);

        lastNameEdit = new QLineEdit(contactGroupBox);
        lastNameEdit->setObjectName(QString::fromUtf8("lastNameEdit"));
        lastNameEdit->setFont(font);

        gridLayout->addWidget(lastNameEdit, 1, 1, 1, 1);

        labelLastName = new QLabel(contactGroupBox);
        labelLastName->setObjectName(QString::fromUtf8("labelLastName"));
        labelLastName->setFont(font);

        gridLayout->addWidget(labelLastName, 1, 0, 1, 1);

        labelBirthDate = new QLabel(contactGroupBox);
        labelBirthDate->setObjectName(QString::fromUtf8("labelBirthDate"));
        labelBirthDate->setFont(font);

        gridLayout->addWidget(labelBirthDate, 3, 0, 1, 1);

        firstNameEdit = new QLineEdit(contactGroupBox);
        firstNameEdit->setObjectName(QString::fromUtf8("firstNameEdit"));
        firstNameEdit->setFont(font);

        gridLayout->addWidget(firstNameEdit, 0, 1, 1, 1);

        labelEmail = new QLabel(contactGroupBox);
        labelEmail->setObjectName(QString::fromUtf8("labelEmail"));
        labelEmail->setFont(font);

        gridLayout->addWidget(labelEmail, 4, 0, 1, 1);

        dateEdit = new QDateEdit(contactGroupBox);
        dateEdit->setObjectName(QString::fromUtf8("dateEdit"));
        dateEdit->setFont(font);
        dateEdit->setCalendarPopup(true);

        gridLayout->addWidget(dateEdit, 3, 1, 1, 1);


        verticalLayout_3->addWidget(contactGroupBox);

        horizontalLayoutButtons = new QHBoxLayout();
        horizontalLayoutButtons->setObjectName(QString::fromUtf8("horizontalLayoutButtons"));
        addButton = new QPushButton(centralwidget_5);
        addButton->setObjectName(QString::fromUtf8("addButton"));
        addButton->setFont(font);

        horizontalLayoutButtons->addWidget(addButton);

        editButton = new QPushButton(centralwidget_5);
        editButton->setObjectName(QString::fromUtf8("editButton"));
        editButton->setFont(font);

        horizontalLayoutButtons->addWidget(editButton);

        deleteButton = new QPushButton(centralwidget_5);
        deleteButton->setObjectName(QString::fromUtf8("deleteButton"));
        deleteButton->setFont(font);

        horizontalLayoutButtons->addWidget(deleteButton);

        horizontalSpacer = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayoutButtons->addItem(horizontalSpacer);


        verticalLayout_3->addLayout(horizontalLayoutButtons);

        statusbar_2 = new QStatusBar(centralwidget_2);
        statusbar_2->setObjectName(QString::fromUtf8("statusbar_2"));
        statusbar_2->setGeometry(QRect(220, 70, 3, 18));
        statusbar_2->setFont(font);
        statusbar_3 = new QStatusBar(centralwidget);
        statusbar_3->setObjectName(QString::fromUtf8("statusbar_3"));
        statusbar_3->setGeometry(QRect(10, 20, 3, 18));
        MainWindow->setCentralWidget(centralwidget);
        menubar = new QMenuBar(MainWindow);
        menubar->setObjectName(QString::fromUtf8("menubar"));
        menubar->setGeometry(QRect(0, 0, 1843, 21));
        MainWindow->setMenuBar(menubar);
        statusbar = new QStatusBar(MainWindow);
        statusbar->setObjectName(QString::fromUtf8("statusbar"));
        MainWindow->setStatusBar(statusbar);

        retranslateUi(MainWindow);

        QMetaObject::connectSlotsByName(MainWindow);
    } // setupUi

    void retranslateUi(QMainWindow *MainWindow)
    {
        MainWindow->setWindowTitle(QCoreApplication::translate("MainWindow", "MainWindow", nullptr));
        labelSearch_3->setText(QCoreApplication::translate("MainWindow", "\320\237\320\276\320\270\321\201\320\272:", nullptr));
        searchEdit_3->setPlaceholderText(QCoreApplication::translate("MainWindow", "\320\237\320\276\320\270\321\201\320\272 \320\277\320\276 \320\262\321\201\320\265\320\274 \320\277\320\276\320\273\321\217\320\274...", nullptr));
        searchButton_3->setText(QCoreApplication::translate("MainWindow", "\320\235\320\260\320\271\321\202\320\270", nullptr));
        clearButton_3->setText(QCoreApplication::translate("MainWindow", "\320\236\321\207\320\270\321\201\321\202\320\270\321\202\321\214", nullptr));
        labelSortInfo_2->setText(QCoreApplication::translate("MainWindow", "\320\235\320\260\320\266\320\274\320\270\321\202\320\265 \320\275\320\260 \320\267\320\260\320\263\320\276\320\273\320\276\320\262\320\276\320\272 \321\201\321\202\320\276\320\273\320\261\321\206\320\260 \320\264\320\273\321\217 \321\201\320\276\321\200\321\202\320\270\321\200\320\276\320\262\320\272\320\270", nullptr));
        contactGroupBox->setTitle(QCoreApplication::translate("MainWindow", "\320\224\320\260\320\275\320\275\321\213\320\265 \320\272\320\276\320\275\321\202\320\260\320\272\321\202\320\260", nullptr));
        addPhoneButton->setText(QCoreApplication::translate("MainWindow", "\320\224\320\276\320\261\320\260\320\262\320\270\321\202\321\214 \321\202\320\265\320\273\320\265\321\204\320\276\320\275", nullptr));
        removePhoneButton->setText(QCoreApplication::translate("MainWindow", "\320\243\320\264\320\260\320\273\320\270\321\202\321\214 \321\202\320\265\320\273\320\265\321\204\320\276\320\275", nullptr));
        labelAddress->setText(QCoreApplication::translate("MainWindow", "\320\220\320\264\321\200\320\265\321\201:", nullptr));
        emailEdit->setPlaceholderText(QCoreApplication::translate("MainWindow", "example@mail.com", nullptr));
        labelPhones->setText(QCoreApplication::translate("MainWindow", "\320\242\320\265\320\273\320\265\321\204\320\276\320\275\321\213:", nullptr));
        addressEdit->setPlaceholderText(QCoreApplication::translate("MainWindow", "\320\222\320\262\320\265\320\264\320\270\321\202\320\265 \320\260\320\264\321\200\320\265\321\201", nullptr));
        labelMiddleName->setText(QCoreApplication::translate("MainWindow", "\320\236\321\202\321\207\320\265\321\201\321\202\320\262\320\276:", nullptr));
        labelFirstName->setText(QCoreApplication::translate("MainWindow", "\320\230\320\274\321\217:*", nullptr));
        middleNameEdit->setPlaceholderText(QCoreApplication::translate("MainWindow", "\320\222\320\262\320\265\320\264\320\270\321\202\320\265 \320\276\321\202\321\207\320\265\321\201\321\202\320\262\320\276", nullptr));
        lastNameEdit->setPlaceholderText(QCoreApplication::translate("MainWindow", "\320\222\320\262\320\265\320\264\320\270\321\202\320\265 \321\204\320\260\320\274\320\270\320\273\320\270\321\216", nullptr));
        labelLastName->setText(QCoreApplication::translate("MainWindow", "\320\244\320\260\320\274\320\270\320\273\320\270\321\217:*", nullptr));
        labelBirthDate->setText(QCoreApplication::translate("MainWindow", "\320\224\320\260\321\202\320\260 \321\200\320\276\320\266\320\264\320\265\320\275\320\270\321\217:", nullptr));
        firstNameEdit->setPlaceholderText(QCoreApplication::translate("MainWindow", "\320\222\320\262\320\265\320\264\320\270\321\202\320\265 \320\270\320\274\321\217", nullptr));
        labelEmail->setText(QCoreApplication::translate("MainWindow", "Email:", nullptr));
        addButton->setText(QCoreApplication::translate("MainWindow", "\320\224\320\276\320\261\320\260\320\262\320\270\321\202\321\214", nullptr));
        editButton->setText(QCoreApplication::translate("MainWindow", "\320\240\320\265\320\264\320\260\320\272\321\202\320\270\321\200\320\276\320\262\320\260\321\202\321\214", nullptr));
        deleteButton->setText(QCoreApplication::translate("MainWindow", "\320\243\320\264\320\260\320\273\320\270\321\202\321\214", nullptr));
    } // retranslateUi

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAINWINDOW_H
