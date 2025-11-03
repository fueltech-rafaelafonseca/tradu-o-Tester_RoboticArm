import QtQuick 2.7
import QtQuick.Controls 2.0
import QtQuick.Layouts 1.3
import QtQuick.Shapes 1.1
Item
{
    id: telaSugestRepair
    width: 880
    height: 481
    signal sugestRepairBackClicked
    property int rows: 1
    property var testResultItemError

//CORES
//------------------------------------------------------------------------------------- Esquema de Cores

    Rectangle{
        id: back_telaSugestRepair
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
            id: topbar_Sugestscr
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
                    PathLine { x: topbar_Sugestscr.width - 80; y: 1 }
                    PathLine { x: topbar_Sugestscr.width - 146; y: 57 }
                    PathLine { x: topbar_Sugestscr.width - 80; y: 57 }
                    PathLine { x: topbar_Sugestscr.width - 80; y: 1 }
                }
            }
            Rectangle {
                id: rec_refresh
                opacity: 1
                width:82
                color: mainVM.colorConfigVM.color1
                radius: 5
                anchors{
                    right: topbar_Sugestscr.right
                    verticalCenter: topbar_Sugestscr.verticalCenter
                    bottom: topbar_Sugestscr.bottom
                }
            }
//-------------------------------------------------------------------------------------   "Sugestões de Reparo"
            Text {
                id: txt_Idprod
                text: qsTr("Sugestões de Reparo")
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
                    horizontalCenter: topbar_Sugestscr.horizontalCenter
                    verticalCenter: topbar_Sugestscr.verticalCenter
                    verticalCenterOffset: 0
                }
                MouseArea{
                    id:egg
                    width: 24
                    anchors {
                        right: parent.right
                        rightMargin: 94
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
                    left: topbar_Sugestscr.left
                    bottom: topbar_Sugestscr.bottom
                    top: topbar_Sugestscr.top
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
                        telaSugestRepair.sugestRepairBackClicked()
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
            id: dash_Sugestscr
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
                    PathLine { x: dash_Sugestscr.width; y: 25 }
                    PathLine { x: dash_Sugestscr.width - 34; y: 90 }
                    PathLine { x: dash_Sugestscr.width - 34; y: dash_Sugestscr.height - 90 }
                    PathLine { x: dash_Sugestscr.width; y: dash_Sugestscr.height - 25 }
                    PathLine { x: dash_Sugestscr.width; y: 25 }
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
                GridView {
                    id: sugest_gridview
                    keyNavigationEnabled : true
                    boundsBehavior: Flickable.StopAtBounds
                    anchors.fill: parent
                    focus: true
                    flow: GridView.FlowTopToBottom
                    clip: true
                    cellHeight: if (gridview_background.height/sugest_gridview.count < gridview_background.height/rows)
                                {
                                    gridview_background.height/rows
                                }
                                else
                                {
                                    gridview_background.height/sugest_gridview.count
                                }

                    cellWidth: if (sugest_gridview.count > rows)
                               {
                                   if (sugest_gridview.count < ((rows*rows)+1))
                                   {
                                       sugest_gridview.width/Math.ceil(sugest_gridview.count/rows)
                                   }
                                   else
                                   {
                                        sugest_gridview.width/rows
                                   }
                               }
                               else
                               {
                                   sugest_gridview.width
                               }
                    ScrollBar.horizontal: ScrollBar {
                        id: indicatorbar2
                        opacity: 0
                        active: true
                        height: 16
                        stepSize: 1 / sugest_gridview.count
                        anchors{
                            left: sugest_gridview.left
                            right: sugest_gridview.right
                        }
                    }
                    Rectangle{
                        id: backScroll2
                        visible: if ( sugest_gridview.count > 1) {true} else {false}
                        width: indicatorbar2.width
                        color: mainVM.colorConfigVM.color1
                        anchors.fill: indicatorbar2
                        radius: height/2
                        border.color: mainVM.colorConfigVM.color5
                        border.width: 2
                        Rectangle{
                            id: backScrollIndicator2
                            height: indicatorbar2.size * sugest_gridview.width
                            color: mainVM.colorConfigVM.color5
                            radius: height/2
                            rotation: 90
                            gradient: Gradient
                            {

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
                            width: backScroll2.height - 0
                            x: (indicatorbar2.position * sugest_gridview.width) + height/2 - 8
                            border.color: mainVM.colorConfigVM.color5
                            border.width: 1.5
                            anchors.verticalCenter: backScroll2.verticalCenter
                        }
                    }

                    model: telaSugestRepair.testResultItemError.RepairSuggestion

                    delegate:  Rectangle{
                        id: backcell
                        color: mainVM.colorConfigVM.color1
                        border.color: mainVM.colorConfigVM.color5
                        border.width: 3
                        radius: 32
                        width: sugest_gridview.cellWidth -5
                        height: if ( sugest_gridview.count > 1) {sugest_gridview.cellHeight - 24} else {sugest_gridview.cellHeight - 5}

                        Rectangle{
                            id:titleLine
                            color: mainVM.colorConfigVM.color3
                            height: 2
                            radius: height/2
                            width: (parent.width - 64) / 2
                            anchors{
                                top: parent.top
                                left: parent.left
                                topMargin: 90
                                leftMargin: 32
                            }
                            Text {
                                id: txt_title
                                width: parent.width - 16
                                horizontalAlignment: Text.AlignLeft
                                color: mainVM.colorConfigVM.color4
                                font.pixelSize: 26
                                font.styleName: "Normal"
                                font.family: "Roboto Medium"
                                text: item.title
                                anchors{
                                    bottom: parent.top
                                    bottomMargin: -5
                                    left: parent.left
                                    leftMargin: 8
                                }
                            }
                        }
                        ListView {
                            id: lt_Line
                            spacing: 42
                            anchors{
                                left: parent.left
                                leftMargin: 32
                                right: parent.right
                                rightMargin: 32
                                bottom: parent.bottom
                                bottomMargin: 16
                                top: parent.top
                                topMargin: 162
                            }
                            interactive: false

                            model: 5

                            delegate:Rectangle{
                                id: textLine
                                color: mainVM.colorConfigVM.color3
                                height: 2
                                radius: height/2
                                width: parent.width
                            }
                            Rectangle {
                                id: txtdescription_background
                                color: "transparent"
                                anchors{
                                    bottom: parent.bottom
                                    right: parent.right
                                    left: parent.left
                                    leftMargin: 8
                                    top: parent.top
                                    topMargin: -25
                                }
                                Text {
                                    id: textdescription
                                    wrapMode: TextEdit.WordWrap
                                    maximumLineCount: 5
                                    lineHeight: 1.52
                                    horizontalAlignment: Text.AlignLeft
                                    color: mainVM.colorConfigVM.color4
                                    font.pixelSize: 24
                                    font.styleName: "Light"
                                    font.family: "Roboto"
                                    text: item.description
                                    anchors.fill: parent
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}
