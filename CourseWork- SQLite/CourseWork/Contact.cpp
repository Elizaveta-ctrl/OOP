#include "Contact.h"
#include <QRegularExpression>
#include <QRegularExpressionMatch>
#include <algorithm>
#include <locale>
#include <ctime>
#include <stdexcept>
#include <QDebug>
#include <QRegExp>

//валидация данных
bool Contact::startsWithLetter(const QString& name) {
    if (name.isEmpty()) return false;

    QChar firstChar = name[0];

    // Проверяем что не начинается на пробел или дефис
    if (firstChar == ' ' || firstChar == '-') {
        return false;
    }

    // Латинские буквы
    if ((firstChar >= 'A' && firstChar <= 'Z') ||
        (firstChar >= 'a' && firstChar <= 'z')) {
        return true;
    }

    // Русские буквы
    if (firstChar >= QChar(0x0410) && firstChar <= QChar(0x044F)) {
        return true;
    }

    return false;
}

bool Contact::noHyphenAtEdges(const QString& name) {
    if (name.isEmpty()) return true;
    return name.front() != '-' && name.back() != '-'; //проверка, что первый и последний символ не дефис
}

bool Contact::containsOnlyAllowedChars(const QString& name) {
    if (name.isEmpty()) return false;

    for (int i = 0; i < name.length(); i++) {
        QChar c = name[i];

        //проверяем однобайтовые символы
        if ((c >= 'A' && c <= 'Z') ||
            (c >= 'a' && c <= 'z') ||
            (c >= '0' && c <= '9') ||
            (c == ' ') ||
            (c == '-') ||
            (c == '\'')) {
            continue;
        }

        //проверяем русские буквы
        if (c >= QChar(0x0410) && c <= QChar(0x044F)) {
            continue;
        }

        return false;
    }
    return true;
}

QString Contact::normalizeNameField(const QString& name) {
    if (name.isEmpty()) { //если полностью пустая строка
        return "";
    }

    //удаляем пробелы в начале и в конце
    QString result = name.trimmed();

    if (result.isEmpty()) {
        return "";
    }

    //заменяем множественные пробелы на один
    while (result.contains(QString("  "))) {
        result = result.replace(QString("  "), QString(" "));
    }

    return result;
}

bool Contact::validateNameField(const QString &name) {
    if (name.isEmpty()) {
        return false;
    }

    QString normalized = normalizeNameField(name);

    if (normalized.isEmpty()) {
        return false;
    }

    //проверка всех условий
    return containsOnlyAllowedChars(normalized) &&  //только разрешенные символы
           startsWithLetter(normalized) &&          //начинается с буквы
           noHyphenAtEdges(normalized);             //не начинается и не заканчивается дефисом
}

bool Contact::validateNames() const {
    return validateNameField(firstName) &&
           validateNameField(lastName) &&
           (middleName.isEmpty() || validateNameField(middleName));
}

QString Contact::normalizeEmail(const QString& email) {
    if (email.isEmpty()) return "";

    //удаление всех пробелов
    QString noSpaces = email;
    noSpaces.replace(" ", "").replace("\t", "").replace("\n", "").replace("\r", "").replace("\f", "").replace("\v", "");

    if (noSpaces.isEmpty()) return "";

    //приведение к нижнему регистру
    QString result = noSpaces.toLower();

    //удаление множественных @ (оставляем только первую)
    int firstAt = result.indexOf(QString("@"));
    if (firstAt != -1) {
        int secondAt = result.indexOf(QString("@"), firstAt + 1);
        if (secondAt != -1) {
            //удаляем все @ после первой
            QString cleanResult;
            bool atFound = false;
            for (QChar c : result) {
                if (c == '@') {
                    if (!atFound) {
                        cleanResult += c;
                        atFound = true;
                    }
                    //пропускаем последующие @
                } else {
                    cleanResult += c;
                }
            }
            result = cleanResult;
        }
    }

    return result;
}

bool Contact::validateEmail(const QString& email) {
    if (email.isEmpty()) return true;

    QString normalized = normalizeEmail(email);
    if (normalized.isEmpty()) return true;

    int atPos = normalized.indexOf(QString("@"));

    //все проверки
    if (atPos == -1 ||      //нет @
        atPos == 0 ||                      //@ в начале
        atPos == normalized.length() - 1 || //@ в конце
        normalized.count('@') != 1) { // Не ровно одна @
        return false;
    }

    //проверяем домен
    QString domain = normalized.mid(atPos + 1);
    int dotPos = domain.indexOf(QString('.'));

    return !(dotPos == -1 || dotPos == 0 || dotPos == domain.length() - 1);
}

bool Contact::validatePhoneNumbers() const {
    //регулярное выражение для конкретных форматов
    QRegExp phonePattern("^((\\+7|8)\\d{10}$|(\\+7|8)\\(\\d{3}\\)\\d{7}$|(\\+7|8)\\(\\d{3}\\)\\d{3}-\\d{2}-\\d{2}$)");

    for (const auto& phone : phoneNumbers) {
        //удаляем пробелы в начале и конце
        QString trimmedPhone = phone.trimmed();

        if (trimmedPhone.isEmpty()) {
            continue; //пустые номера пропускаем
        }

        if (!phonePattern.exactMatch(trimmedPhone)) {
            return false;
        }
    }
    return true;
}

bool Contact::isValidPhoneNumber(const QString& phone) {
    if (phone.isEmpty()) return false;

    QString trimmedPhone = phone.trimmed();

    if (trimmedPhone.isEmpty()) return false;

    QRegExp phonePattern("^((\\+7|8)\\d{10}$|(\\+7|8)\\(\\d{3}\\)\\d{7}$|(\\+7|8)\\(\\d{3}\\)\\d{3}-\\d{2}-\\d{2}$)");
    return phonePattern.exactMatch(trimmedPhone);
}

//конструкторы

//QString имеет эффективную семантику перемещения через copy-on-write (механизм оптимизации,
//при котором реальное копирование данных происходит только при их изменении) =>
//можно не использовать оператор move
Contact::Contact(int _id, QString _firstName, QString _lastName, QString _middleName,
    const BirthDate& _birthDate, QString _address, QString _email):
    id(_id), firstName(_firstName), lastName(_lastName),
    middleName(_middleName), birthDate(_birthDate),
    address(_address), email(_email), phoneNumbers() {}

Contact::Contact(QString _firstName, QString _lastName, QString _middleName,
    const BirthDate& _birthDate, QString _address, QString _email):
    firstName(_firstName), lastName(_lastName),
    middleName(_middleName), birthDate(_birthDate),
    address(_address), email(_email), phoneNumbers() {}

Contact::Contact(const Contact &contact) :
    id(contact.id), firstName(contact.firstName), lastName(contact.lastName),
    middleName(contact.middleName), birthDate(contact.birthDate),
    address(contact.address), email(contact.email), phoneNumbers(contact.phoneNumbers) {}

int Contact::getId() const {
    return id;
}

void Contact::setId(int _id) {
    id = _id;
}

//getters

QString Contact::getFirstName() const {
    return firstName;
}

QString Contact::getLastName() const {
    return lastName;
}

QString Contact::getMiddleName() const {
    return middleName;
}

QString Contact::getBirthDate() const {
    return birthDate.getDate();
}

QString Contact::getAddress() const {
    return address;
}

QString Contact::getEmail() const {
    return email;
}

QVector<QString> Contact::getPhoneNumbers() const {
    return phoneNumbers;
}

//МЕТОДЫ ДЛЯ РАБОТЫ С ТЕЛЕФОНАМИ

void Contact::addPhoneNumber(const QString& phone) {
    if (!isValidPhoneNumber(phone)) {
        return;
    }
    phoneNumbers.push_back(phone);
}

void Contact::addPhoneNumbers(const QVector<QString>& phones) {
    int add = 0;
    int err = 0;

    //сначала проверяем номера
    for (const auto& phone : phones) {
        if (!isValidPhoneNumber(phone)) {
            qWarning() << "Некорректный формат телефонного номера:" << phone;
            err++;
            continue;
        }
        //если номер прошел проверку - добавляем
        phoneNumbers.push_back(phone);
        add++;
    }
    qDebug() << "Добавление телефонов завершено. Успешно:" << QString::number(add) << "с ошибками:" << QString::number(err);
}

void Contact::removePhoneNumber(size_t index) {
    if (index < static_cast<size_t>(phoneNumbers.size())) {
        QString removedPhone = phoneNumbers.at(static_cast<int>(index));
        phoneNumbers.removeAt(static_cast<int>(index));
        qDebug() << "Телефон удален:" << removedPhone << "индекс:" << index;
    }
    else {
        qWarning() << "Несуществующий индекс номера телефона:" << index;
    }
}

void Contact::clearPhoneNumbers() {
    phoneNumbers.clear();
    qDebug() << "Все телефоны удалены.";
}

size_t Contact::getPhoneNumbersCount() const {
    return static_cast<size_t>(phoneNumbers.size());
}

bool Contact::hasPhoneNumbers() const {
    return !phoneNumbers.isEmpty();
}

const QString& Contact::getPhoneNumber(size_t index) const {
    if (index >= static_cast<size_t>(phoneNumbers.size())) {
        qWarning() << "Несуществующий индекс номера телефона:" << index;
        static QString empty = "0";
        return empty;
    }
    return phoneNumbers.at(static_cast<int>(index));
}

//SETTERS

void Contact::setFirstName(const QString& _firstName) {
    QString normalized = normalizeNameField(_firstName);
    if (!validateNameField(normalized)) {
        qWarning() << "Неверное имя:" << _firstName;
        return;
    }
    firstName = normalized;
    qDebug() << "Имя успешно изменено на:" << firstName;
}

void Contact::setLastName(const QString& _lastName) {
    QString normalized = normalizeNameField(_lastName);
    if (!validateNameField(normalized)) {
        qWarning() << "Неверная фамилия:" << _lastName;
        return;
    }
    lastName = normalized;
    qDebug() << "Фамилия успешно изменена на:" << lastName;
}

void Contact::setMiddleName(const QString& _middleName) {
    //отчество может быть пустым
    if (_middleName.isEmpty()) {
        middleName = "";
        qDebug() << "Отчество не введено";
        return;
    }

    QString normalized = normalizeNameField(_middleName);
    if (!validateNameField(normalized)) {
        qWarning() << "Неверное отчество:" << _middleName;
        return;
    }
    middleName = normalized;
    qDebug() << "Отчество успешно изменено на:" << middleName;
}

void Contact::setBirthDate(const BirthDate& _birthDate) {
    //BirthDate уже должна быть валидной
    birthDate = _birthDate;
    qDebug() << "Дата рождения изменена на:" << birthDate.getDate();
}

void Contact::setAddress(const QString& _address) {
    if (_address.isEmpty()) {
        address = "";
        qDebug() << "Адрес очищен";
        return;
    }

    QString trimmedAddress = _address.trimmed();
    if (trimmedAddress.isEmpty()) {
        address = "";
        qDebug() << "Адрес очищен";
    } else {
        address = trimmedAddress;
        qDebug() << "Адрес успешно изменен на:" << address;
    }
}

void Contact::setEmail(const QString& _email) {
    //Email может быть пустым
    if (_email.isEmpty()) {
        email = "";
        qDebug() << "Email очищен";
        return;
    }

    QString normalized = normalizeEmail(_email);
    if (!validateEmail(normalized)) {
        qWarning() << "Неверный email:" << _email;
        return;
    }
    email = normalized;
    qDebug() << "Email успешно изменен на:" << email;
}

void Contact::setPhoneNumbers(const QVector<QString>& _phoneNumbers) {
    QVector<QString> validPh;
    int err = 0;
    // Проверяем каждый телефон перед установкой
    for (const auto& phone : _phoneNumbers) {
        if (!isValidPhoneNumber(phone)) {
            qWarning() << "Неверный формат телефона:" << phone;
            err++;
        } else {
            validPh.push_back(phone);
        }
    }
    if (err > 0) {
        qWarning() << "Не все телефоны были установлены. Ошибок:" << QString::number(err);
    }

    phoneNumbers = validPh;
    qDebug() << "Список телефонов обновлен. Установлено телефонов:" << phoneNumbers.size();
}
