#ifndef CONTACTMANAGER_H
#define CONTACTMANAGER_H

#include "Contact.h"
#include <QVector>
#include <QString>
#include <QFile>

class ContactManager {
    QVector<Contact> contacts;
    QString filename;

public:
    ContactManager(QString _filename = "contacts.txt");

    // Основные операции с контактами
    void addContact(const Contact& contact);
    void removeContact(int index);
    void editContact(int index, const Contact& newContact);
    const QVector<Contact>& getContacts() const;
    QVector<Contact> searchContacts(const QString& searchText) const;

    // Работа с файлами
    bool saveToFile();
    bool loadFromFile();

    // Вспомогательные методы
    void printAllContacts() const;
    int getContactsCount() const;
    bool hasContacts() const;
};

#endif // CONTACTMANAGER_H
