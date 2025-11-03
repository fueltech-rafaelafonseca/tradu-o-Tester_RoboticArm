import QtQuick 2.7
import QtQuick.Controls 2.0
import QtQuick.Layouts 1.3
import QtQuick.Shapes 1.1

Item
{
    id: telaLogin
    width: 416
    height: 481
    signal loginBackClicked
    signal okButtonClicked    

    property int stop: 0

    Keys.onPressed: function(event) {
        if (event.key === Qt.Key_Return || event.key === Qt.Key_Enter) {
            // Simula o clique no botão quando Enter for pressionado
            btn_ok.clicked();
        }
    }

//CORES
//------------------------------------------------------------------------------------- Esquema de Cores


    Rectangle{
        id: back_telawifi
        width: 416
        height: 481
        color: mainVM.colorConfigVM.colorAux1
        anchors{
            centerIn: parent
            verticalCenterOffset: -height/2 + 37
            horizontalCenterOffset: -width/2
        }
        radius: 5

//  TOP BAR
//------------------------------------------------------------------------------------- Barra superior

        Rectangle   {
            id: topbar_loginscr
            x: 4;
            y: 4
            width: 408
            height: 58
            opacity: 1
            color: mainVM.colorConfigVM.color2
            radius: 5
            border.width: 2
            border.color: mainVM.colorConfigVM.color1


//-------------------------------------------------------------------------------------   Botão Refresh
            Shape {
                id: shapeR
                opacity: 1
                ShapePath {
                    strokeWidth: 0.01
                    strokeColor: "transparent"
                    fillColor: mainVM.colorConfigVM.color1
                    capStyle: ShapePath.RoundCap
                    PathLine { x: 328; y: 1 }
                    PathLine { x: 262; y: 57 }
                    PathLine { x: 328; y: 57 }
                    PathLine { x: 328; y: 1 }
                }

            }
            Rectangle {
                id: rec_refresh
                opacity: 1
                width:82
                color: mainVM.colorConfigVM.color1
                radius: 5
                anchors{
                    right: topbar_loginscr.right
                    verticalCenter: topbar_loginscr.verticalCenter
                    bottom: topbar_loginscr.bottom
                }

                Button
                {
                    id:btn_refresh
                    display: AbstractButton.IconOnly
                    icon.source: "qrc:/Icones/rotateArrow.svg"
                    icon.color: mainVM.colorConfigVM.color4
                    icon.height: 30
                    icon.width: 30
                    hoverEnabled: false
                    background: Rectangle{
                        color: "transparent"
                        anchors.fill: btn_refresh
                    }
                    anchors.fill: rec_refresh

                    onClicked: {
                        mainVM.loginVM.refreshButtonClicked()
//                        txt_inf.color = color5
                        rec_ok.opacity = 1
                        txt_qr.forceActiveFocus()

                    }
                    onPressed: {
                        btn_refresh.opacity = 0.6

                    }
                    onReleased: {
                        btn_refresh.opacity = 1

                    }

                }
            }

//-------------------------------------------------------------------------------------   "Login"
            Text {
                id: txt_Login
                text: qsTr("Login")
                font.letterSpacing: 0.5
                font.pixelSize: 36
                horizontalAlignment: Text.AlignHCenter
                verticalAlignment: Text.AlignVCenter
                font.styleName: "Normal"
                font.wordSpacing: 1
                font.family: "Roboto Black"
                font.italic: true
                color: mainVM.colorConfigVM.color4
                anchors{
                    horizontalCenter: topbar_loginscr.horizontalCenter
                    verticalCenter: topbar_loginscr.verticalCenter
                    verticalCenterOffset: 0
                }
                MouseArea{
                    id:egg
                    width: 20
                    anchors {
                        left: parent.left
                        leftMargin: 40
                        bottom: parent.bottom
                        bottomMargin: 2
                        top: parent.top
                        topMargin: 14
                    }
                    enabled: true

                    onPressAndHold: {
                        rec_gonna.visible = true
                    }

                    Rectangle{
                        anchors.fill: parent
                        color: "transparent"
                        opacity: 0.5
                    }
                }
            }
//------------------------------------------------------------------------------------- Botão Voltar
            Shape {
                id:shapeL
                opacity: 1
                ShapePath {
                    strokeWidth: 0.01
                    strokeColor: "transparent"
                    fillColor: mainVM.colorConfigVM.color1
                    capStyle: ShapePath.RoundCap
                    PathLine { x: 80; y: 1 }
                    PathLine { x: 146; y: 57 }
                    PathLine { x: 80; y: 57 }
                    PathLine { x: 80; y: 1 }
                }
            }
            Rectangle {
                id: rec_voltar
                color: mainVM.colorConfigVM.color1
                width:82
                radius: 5
                anchors {
                    left: topbar_loginscr.left
                    bottom: topbar_loginscr.bottom
                    top: topbar_loginscr.top
                }

                Button
                {
                    id:btn_voltar
                    display: AbstractButton.IconOnly
                    icon.source: "qrc:/Icones/back.svg"
                    icon.color: mainVM.colorConfigVM.color4
                    icon.height: 30
                    icon.width: 30
                    hoverEnabled: false
                    background: Rectangle{
                        color: "transparent"
                        anchors.fill: btn_voltar
                    }
                    anchors.fill: rec_voltar

                    onClicked: {
                        telaLogin.loginBackClicked()
                    }
                    onPressed: {
                        btn_voltar.opacity = 0.6

                    }
                    onReleased: {
                        btn_voltar.opacity = 1

                    }

                }
            }

        }

//  DASH PRINCIPAL
//-------------------------------------------------------------------------------------

        Rectangle   {
            id: dash_logscr
            x: 4
            y: 64
            width: 408
            height: 413
            color: mainVM.colorConfigVM.color2
            radius: 5
            border.width: 2
            border.color: mainVM.colorConfigVM.color1

//-------------------------------------------------------------------------------------   Chanfros

            Shape {
                id:shapechanfroL
                opacity: 1
                ShapePath {
                    strokeWidth: 0.01
                    strokeColor: "transparent"
                    fillColor: mainVM.colorConfigVM.color1
                    capStyle: ShapePath.RoundCap
                    PathLine { x: 0; y: 25 }
                    PathLine { x: 34; y: 90 }
                    PathLine { x: 34; y: 323 }
                    PathLine { x: 0; y: 388 }
                    PathLine { x: 0; y: 25 }

                }
            }
            Shape {
                id:shapechanfroR
                opacity: 1
                ShapePath {
                    strokeWidth: 0.01
                    strokeColor: "transparent"
                    fillColor: mainVM.colorConfigVM.color1
                    capStyle: ShapePath.RoundCap
                    PathLine { x: 408; y: 25 }
                    PathLine { x: 374; y: 90 }
                    PathLine { x: 374; y: 323 }
                    PathLine { x: 408; y: 388 }
                    PathLine { x: 408; y: 25 }

                }
            }

//-------------------------------------------------------------------------------------
            Rectangle {
                id: rec_qr
                width: 300
                height: 54
                border.width: 2
                border.color: mainVM.colorConfigVM.colorAux3
                radius:16
                color: mainVM.loginVM.rectangleTextInputColor
                anchors {
                    horizontalCenter: parent.horizontalCenter
                    bottom: rec_ok.top
                    bottomMargin: 16
                }

                TextInput {
                    id: txt_qr
                    enabled: mainVM.loginVM.textInputEnabled
                    text: mainVM.loginVM.password
                    font.pixelSize : 22
                    horizontalAlignment: Text.AlignLeft
                    verticalAlignment: Text.AlignVCenter
                    font.styleName: "Normal"
                    font.family: "Roboto"
                    color: "black"
                    inputMethodHints: Qt.ImhHiddenText
                    echoMode: TextInput.Password//EchoOnEdit
                    passwordCharacter: ""
                    selectByMouse: true
                    maximumLength: 20
                    anchors{
                        fill: parent
                        leftMargin: 16
                        rightMargin: 16
                    }
                    Component.onCompleted: {
                        Qt.callLater(function() {
                            txt_qr.forceActiveFocus()
                        })
                    }
                }
            }
            Rectangle {
                id: rec_instru
                width: 300
                height: 84
                border.width: 2
                border.color: mainVM.colorConfigVM.colorAux3
                radius:16
                color: mainVM.colorConfigVM.color1
                anchors {
                    left: rec_qr.left
                    right: rec_qr.right
                    bottom: rec_qr.top
                    bottomMargin: 16
                }

                Text {
                    id: txt_instru
                    font.pixelSize : 22
                    horizontalAlignment: Text.AlignHCenter
                    verticalAlignment: Text.AlignVCenter
                    font.styleName: "Normal"
                    font.family: "Roboto medium"
                    color: mainVM.colorConfigVM.color4
                    text: qsTr("Escaneie o QRcode do seu crachá para fazer Login")
                    wrapMode: Text.Wrap
                    anchors{
                        fill: parent
                        leftMargin: 16
                        rightMargin: 16
                    }

                }
            }

            Rectangle {
                id: rec_ok
                width: 120
                height: 54
                border.width: 2
                border.color: mainVM.colorConfigVM.colorAux3
                radius:16
                color: mainVM.colorConfigVM.color3
                anchors {
                    horizontalCenter: rec_qr.horizontalCenter
                    bottom: rec_inf.top
                    bottomMargin: 16
                }
                Button
                {
                    id:btn_ok
                    display: AbstractButton.TextBesideIcon
                    icon.source: "qrc:/Icones/check1.svg"
                    icon.color: mainVM.colorConfigVM.color4
                    icon.height: 28
                    icon.width: 28
                    text: "              "
                    hoverEnabled: false
                    background: Rectangle{
                        color: "transparent"
                        anchors.fill: btn_ok
                    }
                    enabled: mainVM.loginVM.buttonOkEnabled
                    anchors.fill: rec_ok

                    onClicked: {
                        mainVM.loginVM.password = txt_qr.text
                        mainVM.loginVM.okButtonClicked()
                        rec_ok.opacity = 0.6
                    }
                    onPressed: {
                        rec_ok.opacity = 0.6
                    }
                    onReleased: {
                        rec_ok.opacity = 1
                    }

                    Text {
                        id: txt_ok
                        anchors{
                            left: parent.left
                            leftMargin: 58
                            top: parent.top
                            bottom: parent.bottom
                            right: parent.right
                        }
                        text: qsTr("OK")
                        horizontalAlignment: Text.AlignLeft
                        verticalAlignment: Text.AlignVCenter
                        color: mainVM.colorConfigVM.color4
                        font.pixelSize: 26
                        font.styleName: "Normal"
                        font.family: "Roboto Medium"
                    }

                }
            }
            Rectangle {
                id: rec_gonna
                visible: false
                width: 200
                height: 200
                border.width: 2
                border.color: mainVM.colorConfigVM.colorAux3
                radius:16
                color: "white"
                anchors.centerIn: parent


                Button
                {
                    id:btn_gonna
                    z:10
                    display: AbstractButton.IconOnly
                    icon.source: "qrc:/Icones/blau.svg"
                    icon.color: "black"
                    icon.height: 200
                    icon.width: 200
                    hoverEnabled: false
                    background: Rectangle{
                        color: "transparent"
                        anchors.fill: btn_gonna
                    }
                    anchors.centerIn: parent

                    onClicked: {
                        rec_gonna.visible = false
                    }
                }
            }
            Rectangle {
                id: rec_inf
                visible: mainVM.loginVM.rectangleInfoVisible
                height: 64
                border.width: 2
                border.color: mainVM.colorConfigVM.colorAux3
                radius:16
                color: mainVM.loginVM.rectangleInfoColor
                anchors {
                    left: rec_qr.left
                    right: rec_qr.right
                    bottom: dash_logscr.bottom
                    bottomMargin: 16
                }

                Text {
                    id: txt_inf
                    font.pixelSize : 22
                    horizontalAlignment: Text.AlignHCenter
                    verticalAlignment: Text.AlignVCenter
                    font.styleName: "Normal"
                    font.family: "Roboto medium"
                    color: mainVM.loginVM.textInfoColor
                    text: mainVM.loginVM.textInfo
                    wrapMode: Text.Wrap
                    anchors{
                        fill: parent
                        leftMargin: 16
                        rightMargin: 16
                    }

                }
            }
            Button
            {
                id:icon_user
                display: AbstractButton.IconOnly
                icon.source: "qrc:/Icones/user.svg"
                icon.color: mainVM.colorConfigVM.color1
                icon.height: 50
                icon.width: 50
                hoverEnabled: false
                background: Rectangle{
                    color: "transparent"
                    anchors.fill: icon_user
                }
                anchors {
                    horizontalCenter: parent.horizontalCenter
                    bottom: rec_instru.top
                    bottomMargin: 16
                }
            }
        }
    }
}
