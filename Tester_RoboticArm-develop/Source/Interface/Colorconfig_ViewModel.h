#ifndef COLORCONFIG_VIEWMODEL_H
#define COLORCONFIG_VIEWMODEL_H

#include <QObject>
#include <QDebug>
#include <QColor>
#include <QTimer>

class Colorconfig_ViewModel : public QObject
{
    Q_OBJECT
    Q_PROPERTY(QColor color1            READ getColor1          WRITE setColor1             NOTIFY color1Changed)
    Q_PROPERTY(QColor color2            READ getColor2          WRITE setColor2             NOTIFY color2Changed)
    Q_PROPERTY(QColor color3            READ getColor3          WRITE setColor3             NOTIFY color3Changed)
    Q_PROPERTY(QColor color4            READ getColor4          WRITE setColor4             NOTIFY color4Changed)
    Q_PROPERTY(QColor color5            READ getColor5          WRITE setColor5             NOTIFY color5Changed)
    Q_PROPERTY(QColor colorAux1         READ getColorAux1       WRITE setColorAux1          NOTIFY colorAux1Changed)
    Q_PROPERTY(QColor colorAux2         READ getColorAux2       WRITE setColorAux2          NOTIFY colorAux2Changed)
    Q_PROPERTY(QColor colorAux3         READ getColorAux3       WRITE setColorAux3          NOTIFY colorAux3Changed)
    Q_PROPERTY(QColor colorAux4         READ getColorAux4       WRITE setColorAux4          NOTIFY colorAux4Changed)
    Q_PROPERTY(QColor colorAux5         READ getColorAux5       WRITE setColorAux5          NOTIFY colorAux5Changed)

    Q_PROPERTY(QColor progressBarColor  READ progressBarColor   WRITE setProgressBarColor   NOTIFY progressBarColorChanged)
    Q_PROPERTY(QColor textBoxColor      READ textBoxColor       WRITE setTextBoxColor       NOTIFY textBoxColorChanged)

    Q_PROPERTY(QColor apiStatusColor    READ apiStatusColor     WRITE setApiStatusColor     NOTIFY apiStatusColorChanged )

    Q_PROPERTY(bool darkTheme           READ getDarkTheme       WRITE setDarkTheme          NOTIFY darkThemeChanged)


    Q_PROPERTY(int posCircleButton      READ getPosCircleButton WRITE setPosCircleButton    NOTIFY posCircleButtonChanged)


public:
    Colorconfig_ViewModel();

    QColor getColor1() const;
    void setColor1(const QColor &newColor1);

    QColor getColor2() const;
    void setColor2(const QColor &newColor2);

    QColor getColor3() const;
    void setColor3(const QColor &newColor3);

    QColor getColor4() const;
    void setColor4(const QColor &newColor4);

    QColor getColor5() const;
    void setColor5(const QColor &newColor5);

    QColor getColorAux1() const;
    void setColorAux1(const QColor &newColorAux1);

    QColor getColorAux2() const;
    void setColorAux2(const QColor &newColorAux2);

    QColor getColorAux3() const;
    void setColorAux3(const QColor &newColorAux3);

    QColor getColorAux4() const;
    void setColorAux4(const QColor &newColorAux4);

    QColor getColorAux5() const;
    void setColorAux5(const QColor &newColorAux5);

    bool getDarkTheme() const;
    void setDarkTheme(bool newDarkTheme);    

    int getPosCircleButton() const;
    void setPosCircleButton(int newPosCircleButton);

    QColor progressBarColor() const;
    void setProgressBarColor(const QColor &newProgressBarColor);

    QColor textBoxColor() const;
    void setTextBoxColor(const QColor &newTextBoxColor);

    Q_INVOKABLE void switchState(bool newSwitchState);

    void changeColor(bool anyFail);
    void resetColors();

    QColor apiStatusColor() const;
    void setApiStatusColor(const QColor &newApiStatusColor);

signals:
    void color1Changed();

    void color2Changed();

    void color3Changed();

    void color4Changed();

    void color5Changed();

    void colorAux1Changed();

    void colorAux2Changed();

    void colorAux3Changed();

    void colorAux4Changed();

    void colorAux5Changed();

    void darkThemeChanged();

    void posCircleButtonChanged();

    void progressBarColorChanged();

    void textBoxColorChanged();

    void apiStatusColorChanged();

private:
    QColor m_color1;
    QColor m_color2;
    QColor m_color3;
    QColor m_color4;
    QColor m_color5;
    QColor m_colorAux1;
    QColor m_colorAux2;
    QColor m_colorAux3;
    QColor m_colorAux4;
    QColor m_colorAux5;  

    bool m_darkTheme;
    int m_posCircleButton;
    QColor m_progressBarColor;
    QColor m_textBoxColor;
    QColor m_apiStatusColor;
};

#endif // COLORCONFIG_VIEWMODEL_H
