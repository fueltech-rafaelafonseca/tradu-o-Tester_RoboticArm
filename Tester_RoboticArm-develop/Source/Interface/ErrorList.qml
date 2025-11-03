import QtQuick 2.15
import QtQuick.Controls 2.0
import QtQuick.Layouts 1.3
import QtQuick.Shapes 1.15

Item
{
    id: telaerror
    height: 600
    width: 1024
    visible: true  


    signal groupClicked(var Group)

    signal errorListBackClicked

    property int stop: 0
    property int lines: 6

//  DASH PRINCIPAL
//------------------------------------------------------------------------------------- Dash Principal

    Rectangle   {
        id: dash_errscr
        x: 8
        y: 74
        width: 1008
        height: 518
        color: mainVM.colorConfigVM.color2
        radius: 5
        border.width: 2
        border.color: mainVM.colorConfigVM.color1
        anchors
        {
            centerIn: parent
            verticalCenterOffset: -height/2 - 8
            horizontalCenterOffset: -width/2 - 8
        }

//-------------------------------------------------------------------------------------   Chanfros

        Shape
        {
            id:shapechanfroL
            opacity: 1
            ShapePath {
                strokeWidth: 0.01
                strokeColor: "transparent"
                fillColor: mainVM.colorConfigVM.color1
                capStyle: ShapePath.RoundCap
                PathLine { x: 0; y: 50 }
                PathLine { x: 34; y: 115 }
                PathLine { x: 34; y: 403 }
                PathLine { x: 0; y: 468 }
                PathLine { x: 0; y: 50 }

            }
        }
        Shape
        {
            id:shapechanfroR
            opacity: 1
            ShapePath
            {
                strokeWidth: 0.01
                strokeColor: "transparent"
                fillColor: mainVM.colorConfigVM.color1
                capStyle: ShapePath.RoundCap
                PathLine { x: 1008; y: 50   }
                PathLine { x: 974;  y: 115  }
                PathLine { x: 974;  y: 403  }
                PathLine { x: 1008; y: 468  }
                PathLine { x: 1008; y: 50   }

            }
        }

//-------------------------------------------------------------------------------------   "Lista de Erros"

        Rectangle {
            id: rect_titleback
            width: 400
            height: 50
            radius: height/2
            color: mainVM.colorConfigVM.color1
            anchors
            {
                horizontalCenter: dash_errscr.horizontalCenter
                verticalCenter: dash_errscr.top
                verticalCenterOffset: 55.5

            }
            Button
            {
                width: height
                height: parent.height
                anchors
                {
                    right: parent.right
                    verticalCenter: parent.verticalCenter
                }
                background: Rectangle {
                    anchors.fill: parent
                    radius: height/2
                    color: mainVM.colorConfigVM.color1
                }
                onClicked: lines = lines+1
            }
            Button
            {
                width: height
                height: parent.height
                anchors
                {
                    left: parent.left
                    verticalCenter: parent.verticalCenter
                }
                background: Rectangle {
                    anchors.fill: parent
                    radius: height/2
                    color: mainVM.colorConfigVM.color1
                }

                onClicked: lines = lines-1
            }


            Text
            {
                id: txt_ListadeErros
                width: 1004
                height: 44
                text: qsTr("Lista de Erros")
                font.pixelSize: 35
                horizontalAlignment: Text.AlignHCenter
                verticalAlignment: Text.AlignVCenter
                font.family: "Roboto Medium"
                font.italic: true
                color: mainVM.colorConfigVM.color4
                anchors.fill: parent
            }
        }

//  GRIDVIEW
//------------------------------------------------------------------------------------- Grid
        Rectangle{

            id: gridbackground
            color: "transparent"
            radius: 16
            anchors{
                right: dash_errscr.right
                rightMargin: 54
                left: dash_errscr.left
                leftMargin: 54
                bottom: dash_errscr.bottom
                bottomMargin: 61
                top: dash_errscr.top
                topMargin: 120
            }

            GridView {
                id: grid_tests
                boundsBehavior: Flickable.StopAtBounds
                anchors.fill: gridbackground
                clip: true
                cellWidth: ((parent.width) / Math.ceil(grid_tests.count/lines)); //o tamanho da celula é o tamanho do gridview dividido pela quantidade de colunas
                cellHeight: gridbackground.height / lines
                flow: GridView.TopToBottom
                anchors{
                    verticalCenter: parent.verticalCenter
                    verticalCenterOffset: 8
                    horizontalCenter: parent.horizontalCenter
                }
                model: mainVM.testResultList.Groups

                delegate: Rectangle {
                    id:rec_cell
                    width: grid_tests.cellWidth
                    height: grid_tests.cellHeight
                    radius: 0
                    color: "transparent"
                    Rectangle{
                        id:rec_error
                        width: grid_tests.cellWidth - 8
                        height: grid_tests.cellHeight - 8
                        radius: 16
                        color: mainVM.colorConfigVM.color1
                        border.color: mainVM.colorConfigVM.color5
                        border.width: 2
                        anchors.centerIn: parent

                        Button
                        {
                            id:btn_error
                            display: AbstractButton.IconOnly
                            icon.source: item.icon
                            icon.color: item.color
                            icon.height: 20 *  6 / lines
                            icon.width: item.iconWidth * 6 /lines
                            hoverEnabled: false
                            background: Rectangle{
                                color: "transparent"
                                anchors.fill: btn_error
                            }
                            anchors {
                                left: rec_error.left
                                verticalCenter: rec_error.verticalCenter
                                leftMargin: 8
                            }

                        }

                        Text {
                            id: txt_testpar1
                            text: item.groupName
                            font.bold: false
                            font.pixelSize: 20 *  6 / lines
                            color: mainVM.colorConfigVM.color4
                            width: rec_error.width - (45 *  6 / lines)
                            elide: Text.ElideRight
                            anchors{
                                left: rec_error.left
                                leftMargin: btn_error.icon.width + 24
                                verticalCenter: parent.verticalCenter
                            }

                        }
                        MouseArea {
                            id: buttonArea
                            anchors.fill: rec_error
                            onClicked: {
                                telaerror.groupClicked(item);
                            }
                            onPressed: {
                                rec_error.opacity = 0.6
                            }
                            onReleased: {
                                rec_error.opacity = 1
                            }
                        }

                    }
                }//delegate
            }
        }
    } //dash
}//geral
