#include "Identity_Model.h"

Identity_Model::Identity_Model(const QString& serialNr) :
    m_SerialNumber(serialNr),
    m_UserName(""),
    m_NickName(""),
    m_CloudToken(""),
    m_HW_Ver(100),
    m_SW_Ver(100),
    m_Product_ID(700),
    m_Product_Var(0)
{

}

const QString& Identity_Model::SerialNumber()
{
    return m_SerialNumber;
}

const QString& Identity_Model::UserName()
{
    return m_UserName;
}

const QString& Identity_Model::NickName()
{
    return m_NickName;
}

const QString& Identity_Model::CloudToken()
{
    return m_CloudToken;
}

void Identity_Model::UserName_Set(const QString& username)
{
    m_UserName = username;
}

const int& Identity_Model::HW_Ver()
{
    return m_HW_Ver;
}

void Identity_Model::HW_Ver_Set(const int& value)
{
    m_HW_Ver = value;
}

const int& Identity_Model::SW_Ver()
{
    return m_SW_Ver;
}

void Identity_Model::SW_Ver_Set(const int& value)
{
    m_SW_Ver = value;
}

const int& Identity_Model::Product_ID()
{
    return m_Product_ID;

}

void Identity_Model::Product_ID_Set(const int& value)
{
    m_Product_ID = value;
}

const int& Identity_Model::Product_Var()
{
    return m_Product_Var;
}

void Identity_Model::Product_Var_Set(const int& value)
{
    m_Product_Var = value;
}

bool Identity_Model::Registered()
{
    if (m_CloudToken != "")
    {
        return true;
    }
    return false;
}

void Identity_Model::NickName_Set(const QString& nickname)
{
    m_NickName = nickname;
}

void Identity_Model::CloudToken_Set(const QString& token)
{
    m_CloudToken = token;
}
