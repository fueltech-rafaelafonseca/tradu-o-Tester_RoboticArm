#include "Colorconfig_ViewModel.h"

Colorconfig_ViewModel::Colorconfig_ViewModel()
{
    m_color1 = "#2b2b2b";
    m_color2 = "#404040";
    m_color3 = "grey";
    m_color4 = "white";
    m_color5 = "#111113";
    m_colorAux1 = "#111113";
    m_colorAux2 = "#ebebed";
    m_colorAux3 = "#111113";
    m_colorAux4 = "#c8c5c9";
    m_colorAux5 = "#ffffff";

    m_progressBarColor = "#efdf1a";
    m_textBoxColor = "#EBEBED";

    // m_apiStatusColor = "#CE1A23";

    //m_darkTheme = true;

    m_posCircleButton = 62;
}

void Colorconfig_ViewModel::switchState(bool newSwitchState)
{
    if(newSwitchState)
    {
        setColor1("#2b2b2b");
        setColor2("#404040");
        setColor3("grey");
        setColor4("white");
        setColor5("#111113");
        setColorAux1("#111113");
        setColorAux2("#ebebed");
        setColorAux3("#111113");
        setColorAux4("#c8c5c9");
        setColorAux5("#ffffff");

        setDarkTheme(true);
        setPosCircleButton(62);
    }
    else
    {
        setColor1("#c8c5c9");
        setColor2("#d8d3d8");
        setColor3("#ebebed");
        setColor4("#2b2b2b");
        setColor5("#b4b4b4");
        setColorAux1("#ebebed");
        setColorAux2("#2b2b2b");
        setColorAux3("#c8c5c9");
        setColorAux4("#111113");
        setColorAux5("#ffffff");

        setDarkTheme(false);
        setPosCircleButton(2);
    }

}

void Colorconfig_ViewModel::changeColor(bool anyFail)
{
    if(anyFail)
    {
        setProgressBarColor("#CE1A23");
        setTextBoxColor("#CE1A23");
    }
    else
    {
        setProgressBarColor("#22bc2f");
        setTextBoxColor("#22bc2f");
    }
}

void Colorconfig_ViewModel::resetColors()
{
    setProgressBarColor("#efdf1a");
    setTextBoxColor("#EBEBED");
}

bool Colorconfig_ViewModel::getDarkTheme() const
{
    return m_darkTheme;
}

void Colorconfig_ViewModel::setDarkTheme(bool newDarkTheme)
{
    if (m_darkTheme == newDarkTheme)
        return;
    m_darkTheme = newDarkTheme;
    emit darkThemeChanged();
}

QColor Colorconfig_ViewModel::getColor1() const
{
    return m_color1;
}

void Colorconfig_ViewModel::setColor1(const QColor &newColor1)
{
    if (m_color1 == newColor1)
        return;
    m_color1 = newColor1;
    emit color1Changed();
}

QColor Colorconfig_ViewModel::getColor2() const
{
    return m_color2;
}

void Colorconfig_ViewModel::setColor2(const QColor &newColor2)
{
    if (m_color2 == newColor2)
        return;
    m_color2 = newColor2;
    emit color2Changed();
}

QColor Colorconfig_ViewModel::getColor3() const
{
    return m_color3;
}

void Colorconfig_ViewModel::setColor3(const QColor &newColor3)
{
    if (m_color3 == newColor3)
        return;
    m_color3 = newColor3;
    emit color3Changed();
}

QColor Colorconfig_ViewModel::getColor4() const
{
    return m_color4;
}

void Colorconfig_ViewModel::setColor4(const QColor &newColor4)
{
    if (m_color4 == newColor4)
        return;
    m_color4 = newColor4;
    emit color4Changed();
}

QColor Colorconfig_ViewModel::getColor5() const
{
    return m_color5;
}

void Colorconfig_ViewModel::setColor5(const QColor &newColor5)
{
    if (m_color5 == newColor5)
        return;
    m_color5 = newColor5;
    emit color5Changed();
}

QColor Colorconfig_ViewModel::getColorAux1() const
{
    return m_colorAux1;
}

void Colorconfig_ViewModel::setColorAux1(const QColor &newColorAux1)
{
    if (m_colorAux1 == newColorAux1)
        return;
    m_colorAux1 = newColorAux1;
    emit colorAux1Changed();
}

QColor Colorconfig_ViewModel::getColorAux2() const
{
    return m_colorAux2;
}

void Colorconfig_ViewModel::setColorAux2(const QColor &newColorAux2)
{
    if (m_colorAux2 == newColorAux2)
        return;
    m_colorAux2 = newColorAux2;
    emit colorAux2Changed();
}

QColor Colorconfig_ViewModel::getColorAux3() const
{
    return m_colorAux3;
}

void Colorconfig_ViewModel::setColorAux3(const QColor &newColorAux3)
{
    if (m_colorAux3 == newColorAux3)
        return;
    m_colorAux3 = newColorAux3;
    emit colorAux3Changed();
}

QColor Colorconfig_ViewModel::getColorAux4() const
{
    return m_colorAux4;
}

void Colorconfig_ViewModel::setColorAux4(const QColor &newColorAux4)
{
    if (m_colorAux4 == newColorAux4)
        return;
    m_colorAux4 = newColorAux4;
    emit colorAux4Changed();
}

QColor Colorconfig_ViewModel::getColorAux5() const
{
    return m_colorAux5;
}

void Colorconfig_ViewModel::setColorAux5(const QColor &newColorAux5)
{
    if (m_colorAux5 == newColorAux5)
        return;
    m_colorAux5 = newColorAux5;
    emit colorAux5Changed();
}

int Colorconfig_ViewModel::getPosCircleButton() const
{
    return m_posCircleButton;
}

void Colorconfig_ViewModel::setPosCircleButton(int newPosCircleButton)
{
    if (m_posCircleButton == newPosCircleButton)
        return;
    m_posCircleButton = newPosCircleButton;
    emit posCircleButtonChanged();
}

QColor Colorconfig_ViewModel::progressBarColor() const
{
    return m_progressBarColor;
}

void Colorconfig_ViewModel::setProgressBarColor(const QColor &newProgressBarColor)
{
    if (m_progressBarColor == newProgressBarColor)
        return;
    m_progressBarColor = newProgressBarColor;
    emit progressBarColorChanged();
}

QColor Colorconfig_ViewModel::textBoxColor() const
{
    return m_textBoxColor;
}

void Colorconfig_ViewModel::setTextBoxColor(const QColor &newTextBoxColor)
{
    if (m_textBoxColor == newTextBoxColor)
        return;
    m_textBoxColor = newTextBoxColor;
    emit textBoxColorChanged();
}

QColor Colorconfig_ViewModel::apiStatusColor() const
{
    return m_apiStatusColor;
}

void Colorconfig_ViewModel::setApiStatusColor(const QColor &newApiStatusColor)
{
    if (m_apiStatusColor == newApiStatusColor)
        return;
    m_apiStatusColor = newApiStatusColor;
    emit apiStatusColorChanged();
}
