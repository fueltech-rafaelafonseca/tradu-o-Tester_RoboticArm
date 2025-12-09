import QtQuick 2.7
import QtQuick.Controls 2.0
import QtQuick.Layouts 1.3
import QtQuick.Shapes 1.1

Item
{
    id: telaWifi
    signal wifiBackClicked
    width: 416
    height: 481
    property int stop: 0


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
            id: topbar_wifiscr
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
                    right: topbar_wifiscr.right
                    verticalCenter: topbar_wifiscr.verticalCenter
                    bottom: topbar_wifiscr.bottom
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
                        telaWifi.wifiBackClicked()
                    }
                    onPressed: {
                        btn_refresh.opacity = 0.6

                    }
                    onReleased: {
                        btn_refresh.opacity = 1

                    }

                }
            }

//-------------------------------------------------------------------------------------   "Wi-fi"
            Text {
                id: txt_WiFi
                text: qsTr("Wi-fi")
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
                    horizontalCenter: topbar_wifiscr.horizontalCenter
                    verticalCenter: topbar_wifiscr.verticalCenter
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
                id: rec_config
                color: mainVM.colorConfigVM.color1
                width:82
                radius: 5
                anchors {
                    left: topbar_wifiscr.left
                    bottom: topbar_wifiscr.bottom
                    top: topbar_wifiscr.top
                }

                Button
                {
                    id:btn_config
                    display: AbstractButton.IconOnly
                    icon.source: "qrc:/Icones/back.svg"
                    icon.color: mainVM.colorConfigVM.color4
                    icon.height: 30
                    icon.width: 30
                    hoverEnabled: false
                    background: Rectangle{
                        color: "transparent"
                        anchors.fill: btn_config
                    }
                    anchors.fill: rec_config

                    onClicked: {
                        telaWifi.wifiBackClicked()
                    }
                    onPressed: {
                        btn_config.opacity = 0.6

                    }
                    onReleased: {
                        btn_config.opacity = 1

                    }

                }
            }

        }

//  DASH PRINCIPAL
//-------------------------------------------------------------------------------------

        Rectangle   {
            id: dash_wifiscr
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
            ListView
            {
                id:listId
                spacing: 5
                clip: true
                anchors {
                    horizontalCenter: parent.horizontalCenter
                    right: parent.right
                    rightMargin: 42
                    top: parent.top
                    topMargin: 42
                    bottom: parent.bottom
                    bottomMargin:32
                }
                ScrollBar.vertical: ScrollBar {
                    id: indicatorbar
                    opacity: 0
                    active: true
                    width: 16
                    stepSize: 1 / listId.count
                    anchors{
                        top: listId.top
                        right: listId.right
                    }
                }
                Rectangle{
                    id: backScroll
                    visible: if ( listId.count > 5) {true} else {false}
                    width: indicatorbar.width
                    color: mainVM.colorConfigVM.color1
                    anchors.fill: indicatorbar
                    radius: width/2
                    border.color: mainVM.colorConfigVM.color5
                    border.width: 2
                    Rectangle{
                        id: backScrollIndicator
                        width: backScroll.width - 0
                        color: mainVM.colorConfigVM.color5
                        radius: width/2
                        gradient: Gradient {
                            GradientStop {
                                position: 0.14;
                                color: mainVM.colorConfigVM.color2;
                            }
                            GradientStop {
                                position: 0.5;
                                color: mainVM.colorConfigVM.color3;
                            }
                            GradientStop {
                                position: 0.860;
                                color: mainVM.colorConfigVM.color2;
                            }
                        }
                        height: indicatorbar.size * listId.height
                        y: indicatorbar.position * listId.height
                        border.color: mainVM.colorConfigVM.color5
                        border.width: 1.5
                        anchors.horizontalCenter: backScroll.horizontalCenter
                    }
                }
                model: mainVM.wifiVM.Networks
                delegate: Item
                {
                    id: delegateItemId
                    width: listId.width
                    height: 64
                    Rectangle
                    {
                        id: backltview
                        radius: 16
                        color: mainVM.colorConfigVM.color1
                        border.width: 2
                        border.color: mainVM.colorConfigVM.color5
                        anchors{
                            right: parent.right
                            rightMargin: if (backScroll.visible == true) {24} else {8}
                            left: parent.left
                            leftMargin: 8
                            verticalCenter: parent.verticalCenter
                            top: parent.top
                            topMargin: 3
                        }

                        Image
                        {
                            id: signalBarImgId
                            source: item.Bars >=  4 ? "qrc:/Icones/signalbar_4bars.png" :
                                    item.Bars === 3 ? "qrc:/Icones/signalbar_3bars.png" :
                                    item.Bars === 2 ? "qrc:/Icones/signalbar_2bars.png" :
                                                      "qrc:/Icones/signalbar_1bars.png"
                            anchors.verticalCenter: parent.verticalCenter
                            anchors.left: parent.left
                            anchors.leftMargin: 10
                            width: delegateItemId.height - 20
                            height: signalBarImgId.width
                            visible: true
                            fillMode: Image.PreserveAspectFit
                        }
                        Text
                        {
                            id: networkSSIId
                            anchors.topMargin: 10
                            anchors.top: parent.top
                            anchors.left: signalBarImgId.right
                            anchors.right: parent.right
                            text: item.Connected ? item.SSI + qsTr(" (conectado)"): item.SSI
                            color: mainVM.colorConfigVM.color4
                            font.family: "Roboto Medium"
                            font.pixelSize: 18
                            font.bold: true
                            elide: Text.ElideRight
                            leftPadding: 10
                        }
                        Text
                        {
                            id: networkSecurityId
                            anchors.top: networkSSIId.bottom
                            anchors.left: signalBarImgId.right
                            anchors.right: parent.right
                            text: item.Security
                            color: mainVM.colorConfigVM.color4
                            font.family: "Roboto Medium"
                            font.pixelSize: 14
                            elide: Text.ElideRight
                            leftPadding: 10
                        }
                        MouseArea
                        {
                            anchors.fill: parent
                            onClicked:
                            {
                                mainVM.wifiVM.scanMode(false);
                                wifiConnectId.password = "";
                                wifiConnectId.wifi_Item =  listId.model.get(index)
                                wifiConnectId.open();
                            }
                        }
                    }
                }
            }
        }
    }
    WiFi_Connect
    {
        id: wifiConnectId

        onCancel:
        {
            mainVM.wifiVM.scanMode(true);
            close();
        }
        onConnect:
        {
            close();
            mainVM.wifiVM.networkConnect(wifiConnectId.wifi_Item, password);
            mainVM.wifiVM.scanMode(true);
        }
    }
}
