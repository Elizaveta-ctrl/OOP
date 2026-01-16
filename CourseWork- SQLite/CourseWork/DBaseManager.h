#ifndef DBASEMANAGER_H
#define DBASEMANAGER_H

#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>
#include <QVariant>
#include <QMessageBox>
#include <QDebug>
#include "Contact.h"
#include "BirthDate.h"

class DBaseManager
{
private:
    QSqlDatabase db;
    QString dbName;

public:
    DBaseManager(const QString &databaseName = "phonebook.db");
    ~DBaseManager();

    bool connect();
    void disconnect();
    bool isConnected() const;

    bool createTables();

    bool addContact(const Contact &contact);
    bool updateContact(int id, const Contact &contact);
    bool deleteContact(int id);

    QVector<Contact> loadAllContacts();
    int getNextContactId();

    QString getLastError() const;
};

#endif // DBASEMANAGER_H
