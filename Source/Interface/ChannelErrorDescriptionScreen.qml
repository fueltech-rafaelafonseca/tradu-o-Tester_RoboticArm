import QtQuick 2.7
import QtQuick.Controls 2.0
import QtQuick.Layouts 1.3
import QtQuick.Shapes 1.1
Item
{
    id: channelErrorDescriptScr
    width: 880
    height: 481
    signal channelErrDescriptBackClicked
    property int rows: 1
    property var channelDescription

    signal sugestRepairChannelClicked (var item)

//CORES
//------------------------------------------------------------------------------------- Esquema de Cores

    Rectangle{
        id: back_channelErrorDescriptScr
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
            id: topbar_channelErrorDescriptScr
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
                    PathLine { x: topbar_channelErrorDescriptScr.width - 80; y: 1 }
                    PathLine { x: topbar_channelErrorDescriptScr.width - 146; y: 57 }
                    PathLine { x: topbar_channelErrorDescriptScr.width - 80; y: 57 }
                    PathLine { x: topbar_channelErrorDescriptScr.width - 80; y: 1 }
                }
            }
            Rectangle {
                id: rec_refresh
                opacity: 1
                width:82
                color: mainVM.colorConfigVM.color1
                radius: 5
                anchors{
                    right: topbar_channelErrorDescriptScr.right
                    verticalCenter: topbar_channelErrorDescriptScr.verticalCenter
                    bottom: topbar_channelErrorDescriptScr.bottom
                }
            }
//-------------------------------------------------------------------------------------   "Canal Descrição de Erro"
            Text {
                id: txt_Idprod
                text: channelErrorDescriptScr.channelDescription.channel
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
                    horizontalCenter: topbar_channelErrorDescriptScr.horizontalCenter
                    verticalCenter: topbar_channelErrorDescriptScr.verticalCenter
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
                    left: topbar_channelErrorDescriptScr.left
                    bottom: topbar_channelErrorDescriptScr.bottom
                    top: topbar_channelErrorDescriptScr.top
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
                        channelErrorDescriptScr.channelErrDescriptBackClicked()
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
            id: dash_channelErrorDescriptScr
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
                    PathLine { x: dash_channelErrorDescriptScr.width; y: 25 }
                    PathLine { x: dash_channelErrorDescriptScr.width - 34; y: 90 }
                    PathLine { x: dash_channelErrorDescriptScr.width - 34; y: dash_channelErrorDescriptScr.height - 90 }
                    PathLine { x: dash_channelErrorDescriptScr.width; y: dash_channelErrorDescriptScr.height - 25 }
                    PathLine { x: dash_channelErrorDescriptScr.width; y: 25 }
                }
            }
//-------------------------------------------------------------------------------------
            Rectangle {
                id: gridview_background
                color: "transparent"
                anchors{
                    horizontalCenter: parent.horizontalCenter
                    verticalCenter: parent.verticalCenter
                    right: parent.right
                    rightMargin: 50
                    bottom: parent.bottom
                    bottomMargin: 16
                }
                Rectangle
                {
                    id: backcell
                    color: mainVM.colorConfigVM.color1
                    border.color: mainVM.colorConfigVM.color5
                    border.width: 3
                    radius: 32
                    width: 772//channelErrorDescriptScr.width /1.14
                    height: 375
                    Rectangle {
                        id: txtdescription_background
                        color: "transparent"
                        anchors{
                            bottom: parent.bottom
                            right: parent.right
                            rightMargin: 25
                            left: parent.left
                            leftMargin: 25
                            top: parent.top
                            topMargin: 25
                        }
                        Text {
                            id: textdescription
                            horizontalAlignment: Text.AlignLeft
                            color: mainVM.colorConfigVM.color4
                            font.pixelSize: 25
                            font.styleName: "Light"
                            font.family: "Roboto"
                            text: channelErrorDescriptScr.channelDescription.errorDescription
                            wrapMode: Text.WrapAnywhere
                            width: txtdescription_background.width-20
                        }
                        TesterButton
                        {
                            id: btn_Sugest
                            width: 300
                            testerButtonIconWidth: 35
                            visible: true
                            testerButtonIcon: "qrc:/Icones/tool.svg"
                            anchors {
                                horizontalCenter: parent.horizontalCenter
                                bottom: parent.bottom
                                bottomMargin: 10
                            }
                                testerButtonText: qsTr(" Sugestões de Reparo")
                            enabled: true//mainVM.finishProductButtonEnable
                            onTesterButtonClicked:
                            {
                                channelErrorDescriptScr.sugestRepairChannelClicked(channelDescription)
                            }
                        }
                    }
                }
            }
        }
    }
}
