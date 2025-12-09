import QtQuick 2.7
import QtQuick.Controls 2.0
import QtQuick.Layouts 1.3
import QtQuick.Shapes 1.1

Item
{
    id: telaSerial
    width: 416
    height: 481
    signal serialBackClicked
    // signal declineButtonClicked
    // signal confirmButtonClicked

    property int stop: 0

    Keys.onPressed: function(event) {
        if (event.key === Qt.Key_Return || event.key === Qt.Key_Enter) {
            // Simula o clique no botão quando Enter for pressionado
            btn_confirm.clicked();
        }
    }

//CORES
//------------------------------------------------------------------------------------- Esquema de Cores
    Rectangle{
        id: back_telaSerial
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
            id: topbar_serialscr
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
                    right: topbar_serialscr.right
                    verticalCenter: topbar_serialscr.verticalCenter
                    bottom: topbar_serialscr.bottom
                }
            }

//-------------------------------------------------------------------------------------   "Serial"
            Text {
                id: txt_Login
                text: qsTr("Serial")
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
                    horizontalCenter: topbar_serialscr.horizontalCenter
                    verticalCenter: topbar_serialscr.verticalCenter
                    verticalCenterOffset: 0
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
                    left: topbar_serialscr.left
                    bottom: topbar_serialscr.bottom
                    top: topbar_serialscr.top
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
                        telaSerial.serialBackClicked()
                        mainVM.slot_serialDeclineButtonClicked()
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
            id: dash_serialscr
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

//------------------------------------------------------------------------------------- Serial Icon
            Button
            {
                id:icon_user
                display: AbstractButton.IconOnly
                icon.source: "qrc:/Icones/serial.svg"
                icon.color: mainVM.colorConfigVM.color4
                icon.height: 55
                icon.width: 60
                hoverEnabled: false
                background: Rectangle{
                    color: "transparent"
                    anchors.fill: icon_user
                }
                anchors {
                    horizontalCenter: parent.horizontalCenter
                    top: dash_serialscr.top
                    topMargin: 10
                }
            }

//------------------------------------------------------------------------------------- Intrucoes
            Rectangle {
                id: rec_qr
                width: 315
                height: 54
                visible: false
                border.width: 2
                border.color: mainVM.colorConfigVM.colorAux3
                radius:16
                color: mainVM.loginVM.rectangleTextInputColor
                anchors {
                    horizontalCenter: parent.horizontalCenter
                    bottom: btn_confirm.top
                    bottomMargin: 16
                }
            }

            Rectangle {
                id: rec_instru
                width: 315
                height: 75
                border.width: 2
                border.color: mainVM.colorConfigVM.colorAux3
                radius:16
                color: mainVM.colorConfigVM.color1
                anchors {
                    left: rec_qr.left
                    right: rec_qr.right
                    top: icon_user.bottom
                    topMargin: 15
                }

                Text {
                    id: txt_instru
                    font.pixelSize : 22
                    horizontalAlignment: Text.AlignHCenter
                    verticalAlignment: Text.AlignVCenter
                    font.styleName: "Normal"
                    font.family: "Roboto medium"
                    color: mainVM.colorConfigVM.color4
                    text: qsTr("Serial gravado na placa:\n").arg(mainVM.textSerialNumber)
                    wrapMode: Text.Wrap
                    anchors{
                        fill: parent
                        leftMargin: 16
                        rightMargin: 16
                    }
                }
            }

            Rectangle {
                id: rec_pergunta
                width: 300
                height: 75
                visible: true
                border.width: 2
                border.color: mainVM.colorConfigVM.colorAux3
                radius:16
                color: mainVM.colorConfigVM.color1
                anchors {
                    left: rec_qr.left
                    right: rec_qr.right
                    top: rec_instru.bottom
                    topMargin: 25
                }

                Text {
                    id: txt_pergunta
                    font.pixelSize : 22
                    horizontalAlignment: Text.AlignHCenter
                    verticalAlignment: Text.AlignVCenter
                    font.styleName: "Normal"
                    font.family: "Roboto medium"
                    color: mainVM.colorConfigVM.color4
                    text: qsTr("Regravar com o Serial\n%1?").arg(mainVM.textqrCode)
                    wrapMode: Text.Wrap
                    anchors{
                        fill: parent
                        leftMargin: 16
                        rightMargin: 16
                    }
                }
            }

//------------------------------------------------------------------------------------- Botao Confirmar
            Button {
                id: btn_confirm
                display: AbstractButton.TextBesideIcon
                visible: true
                enabled: true
                width: 120
                height: 50
                icon {
                    source: "qrc:/Icones/check.svg"
                    color: mainVM.colorConfigVM.color4
                    height: 29
                    width: 23
                }
                text: qsTr("  Sim")
                font {
                    pixelSize: 25
                    styleName: "Normal"
                    family: "Roboto Medium"
                }
                palette {
                    buttonText: mainVM.colorConfigVM.color4
                }
                background: Rectangle {
                    color: "#22bc2f"
                    radius: 16
                    border.width: 2
                    border.color: mainVM.colorConfigVM.color5
                }
                anchors {
                    left: rec_pergunta.left
                    leftMargin: 20
                    top: rec_pergunta.bottom
                    topMargin: 30
                }
                hoverEnabled: false
                onClicked: {
                    telaSerial.serialBackClicked()
                    mainVM.slot_serialConfirmButtonClicked()
                }
                onPressed: {
                    opacity = 0.6
                }
                onReleased: {
                    opacity = 1

                }
            }

//------------------------------------------------------------------------------------- Botao Recusar
            Button {
                id: btn_decline
                display: AbstractButton.TextBesideIcon
                visible: true
                enabled: true
                width: 120
                height: 50
                icon {
                    source: "qrc:/Icones/cancel.svg"
                    color: mainVM.colorConfigVM.color4
                    height: 29
                    width: 23
                }
                text: qsTr("  Não")
                font {
                    pixelSize: 25
                    styleName: "Normal"
                    family: "Roboto Medium"
                }
                palette {
                    buttonText: mainVM.colorConfigVM.color4
                }
                background: Rectangle {
                    color: "#CE1A23"
                    radius: 16
                    border.width: 2
                    border.color: mainVM.colorConfigVM.color5
                }
                anchors {
                    verticalCenter: btn_confirm.verticalCenter
                    right: rec_pergunta.right
                    rightMargin: 20
                }
                hoverEnabled: false
                onClicked: {
                    telaSerial.serialBackClicked()
                    mainVM.slot_serialDeclineButtonClicked()
                }
                onPressed: {
                    opacity = 0.6
                }
                onReleased: {
                    opacity = 1

                }
            }
        }
    }
}
