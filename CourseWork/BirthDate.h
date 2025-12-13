#ifndef BIRTHDATE_H
#define BIRTHDATE_H
#include <QString>

class BirthDate {
    int year;
    int month;
    int day;
    static bool ValidDate(int _year, int _month, int _day);
public:
    BirthDate(int _year, int _month, int _day);
    BirthDate(const BirthDate &OtherDate);
    //getters
    QString getDate() const;
    int getYear() const;
    int getMonth() const;
    int getDay() const;
    //setters
    void SetDate(int _year, int _month, int _day);
};

#endif //BIRTHDATE_H
