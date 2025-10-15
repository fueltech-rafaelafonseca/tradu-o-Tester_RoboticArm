#ifndef IDENTITY_MODEL_H
#define IDENTITY_MODEL_H

#include <QObject>
#include <QString>

class Identity_Model
{
public:
    explicit Identity_Model(const QString& serialNr);

    const QString& SerialNumber();

    const QString& NickName();
    void NickName_Set(const QString& nickname);

    const QString& CloudToken();
    void CloudToken_Set(const QString& token);

    const QString& UserName();
    void UserName_Set(const QString& username);

    const int& HW_Ver();
    void HW_Ver_Set(const int& value);

    const int& SW_Ver();
    void SW_Ver_Set(const int& value);

    const int& Product_ID();
    void Product_ID_Set(const int& value);

    const int& Product_Var();
    void Product_Var_Set(const int& value);

    bool Registered();



private:
    QString m_SerialNumber;
    QString m_UserName;
    QString m_NickName;
    QString m_CloudToken;

    int m_HW_Ver;
    int m_SW_Ver;
    int m_Product_ID;
    int m_Product_Var;
};

#endif // IDENTITY_MODEL_H
