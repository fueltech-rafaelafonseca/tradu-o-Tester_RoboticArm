import QtQuick 2.7
import QtQuick.Controls 2.0
import QtQuick.Layouts 1.3
import QtQuick.Shapes 1.1
Item
{
    id: telaLerProduto
    width: 700
    height: 481
    signal productReadBackClicked
    signal okButtonClicked
    property int stop: 0
    Keys.onPressed: function(event) {
        if (event.key === Qt.Key_Return || event.key === Qt.Key_Enter || event.key === Qt.Key_Tab) {
            btn_ok.clicked();
        }
    }
//CORES
//------------------------------------------------------------------------------------- Esquema de Cores

    Rectangle{
        id: back_telaLerProduto
        width: parent.width
        height: parent.height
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
            id: topbar_lerscr
            x: 4;
            y: 4
            width: parent.width - 8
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
                    PathLine { x: topbar_lerscr.width - 80; y: 1 }
                    PathLine { x: topbar_lerscr.width - 146; y: 57 }
                    PathLine { x: topbar_lerscr.width - 80; y: 57 }
                    PathLine { x: topbar_lerscr.width - 80; y: 1 }
                }
            }
//-------------------------------------------------------------------------------------   Botão Refresh
            Rectangle {
                id: rec_refresh
                opacity: 1
                width:82
                color: mainVM.colorConfigVM.color1
                radius: 5
                anchors{
                    right: topbar_lerscr.right
                    verticalCenter: topbar_lerscr.verticalCenter
                    bottom: topbar_lerscr.bottom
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
                        mainVM.productReadVM.refreshButtonClicked()
                        rec_ok.opacity = 1
                        txt_qr.forceActiveFocus()
                    }
                    onPressed: {
                        btn_refresh.opacity = 0.6
                    }
                    onReleased: {
                        btn_refresh.opacity = 1
                    }
                    //enabled: mainVM.productReadVM.buttonOkEnabled
                }
            }
//-------------------------------------------------------------------------------------   "Identificação de Produto"
            Text {
                id: txt_Idprod
                text: qsTr("Identificação de Produto")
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
                    horizontalCenter: topbar_lerscr.horizontalCenter
                    verticalCenter: topbar_lerscr.verticalCenter
                    verticalCenterOffset: 0
                }
                MouseArea{
                    id:egg
                    width: 24
                    anchors {
                        right: parent.right
                        rightMargin: 108
                        bottom: parent.bottom
                        bottomMargin: 2
                        top: parent.top
                        topMargin: 2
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
                    left: topbar_lerscr.left
                    bottom: topbar_lerscr.bottom
                    top: topbar_lerscr.top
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
                        telaLerProduto.productReadBackClicked()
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
            id: dash_lerscr
            x: 4
            y: 64
            width: parent.width - 8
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
                    PathLine { x: dash_lerscr.width; y: 25 }
                    PathLine { x: dash_lerscr.width - 34; y: 90 }
                    PathLine { x: dash_lerscr.width - 34; y: dash_lerscr.height - 90 }
                    PathLine { x: dash_lerscr.width; y: dash_lerscr.height - 25 }
                    PathLine { x: dash_lerscr.width; y: 25 }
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
                color: mainVM.productReadVM.rectangleTextInputColor
                anchors {
                    horizontalCenter: parent.horizontalCenter
                    bottom: rec_ok.top
                    bottomMargin: 16
                }
                TextInput {
                    id: txt_qr
//                    enabled: mainVM.productReadVM.textInputEnabled
                    enabled: true
                    text: mainVM.productReadVM.qrCode
                    font.pixelSize : 22
                    horizontalAlignment: Text.AlignLeft
                    verticalAlignment: Text.AlignVCenter
                    font.styleName: "Normal"
                    font.family: "Roboto"
                    color: "black"
                    inputMethodHints: Qt.ImhHiddenText
                    echoMode: TextInput.Normal//EchoOnEdit
                    selectByMouse: true
                    maximumLength: 25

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
                    text: qsTr("Escaneie o QRcode da PCB ou Produto")
                    wrapMode: Text.Wrap
                    anchors{
                        fill: parent
                        leftMargin: 16
                        rightMargin: 16
                    }
                }
            }
            TesterButton
            {
                id: rec_ok
                width: 120
                testerButtonIcon: "qrc:/Icones/check1.svg"
                testerButtonIconWidth: 30
                anchors {
                    horizontalCenter: rec_qr.horizontalCenter
                    bottom: rec_inf.top
                    bottomMargin: 16
                }
                testerButtonText: qsTr(" OK")
                //enabled: mainVM.productReadVM.buttonOkEnabled
                onTesterButtonClicked:
                {
                    mainVM.productReadVM.qrCode = txt_qr.text
                    mainVM.productReadVM.okButtonClicked()
                    //telaLerProduto.productReadBackClicked()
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
                visible: mainVM.productReadVM.rectangleInfoVisible
                height: 64
                border.width: 2
                border.color: mainVM.colorConfigVM.colorAux3
                radius:16
                color: mainVM.productReadVM.rectangleInfoColor
                anchors {
                    left: rec_qr.left
                    right: rec_qr.right
                    bottom: dash_lerscr.bottom
                    bottomMargin: 16
                }
                Text {
                    id: txt_inf
                    font.pixelSize : 22
                    horizontalAlignment: Text.AlignHCenter
                    verticalAlignment: Text.AlignVCenter
                    font.styleName: "Normal"
                    font.family: "Roboto medium"
                    color: mainVM.productReadVM.textInfoColor
                    text: mainVM.productReadVM.textInfo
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
                id:icon_qrcode
                display: AbstractButton.IconOnly
                icon.source: "qrc:/Icones/qrcode.svg"
                icon.color: mainVM.colorConfigVM.color1
                icon.height: 55
                icon.width: 50
                hoverEnabled: false
                background: Rectangle{
                    color: "transparent"
                    anchors.fill: icon_qrcode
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
