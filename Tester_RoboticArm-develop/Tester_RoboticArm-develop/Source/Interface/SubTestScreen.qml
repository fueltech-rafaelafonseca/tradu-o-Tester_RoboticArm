import QtQuick 2.7
import QtQuick.Controls 2.0
import QtQuick.Layouts 1.3
import QtQuick.Shapes 1.1

Item
{
    id: subtstScr
    visible: true
    width: 1024
    height: 600

    property var testResultGroup
    property var testResultItemError
    property int opacityDuration: 100

    signal subTestBackClicked
    signal sugestRepairClicked (var item)
    signal channelErrorClicked (var item)
    signal repairSuggestion

    //  DASH PRINCIPAL
    //-------------------------------------------------------------------------------------

    Rectangle
    {
        id: dash_erro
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

        Shape {
            id:shapechanfroL
            opacity: 1
            ShapePath
            {
                strokeWidth: 0.01
                strokeColor: "transparent"
                fillColor: mainVM.colorConfigVM.color1
                capStyle: ShapePath.RoundCap
                PathLine { x: 0;  y: 50  }
                PathLine { x: 34; y: 115 }
                PathLine { x: 34; y: 403 }
                PathLine { x: 0;  y: 468 }
                PathLine { x: 0;  y: 50  }
            }
        }
        Shape {
            id:shapechanfroR
            opacity: 1
            ShapePath
            {
                strokeWidth: 0.01
                strokeColor: "transparent"
                fillColor: mainVM.colorConfigVM.color1
                capStyle: ShapePath.RoundCap
                PathLine { x: 1008; y: 50  }
                PathLine { x: 974;  y: 115 }
                PathLine { x: 974;  y: 403 }
                PathLine { x: 1008; y: 468 }
                PathLine { x: 1008; y: 50  }
            }
        }



        //-------------------------------------------------------------------------------------   "Título"


        Rectangle
        {
            id: rect_titleback
            width: 480
            height: 54
            color: mainVM.colorConfigVM.color1
            radius: height/2
            anchors
            {
                horizontalCenter: dash_erro.horizontalCenter
                top: dash_erro.top
                topMargin: 30.5

            }

            Text
            {
                id: txt_TestName
                y: 0
                width: 1004
                height: 44
                text: subtstScr.testResultGroup.groupName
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
        Rectangle
        {
            id: gridbackground
            color: "transparent"
            radius: 16
            anchors
            {
                right: dash_erro.right
                rightMargin: 54
                left: dash_erro.left
                leftMargin: 54
                bottom: dash_erro.bottom
                bottomMargin: 21
                top: dash_erro.top
                topMargin: 105
            }

            GridLayout
            {
                id: grid_tests
                anchors.fill: gridbackground
                columns: 2
                rows: 1
                columnSpacing: 8
                rowSpacing: grid_tests.columnSpacing

                //-------------------------------------------------------------------------------------
                Rectangle {
                    id: rect_GridL
                    color: "transparent"
                    radius: 16
                    width: (dash_erro.width - 108)/2
                    Layout.fillHeight: true

                    ButtonGroup
                    {
                        id: buttonGroup
                    }

                    ListView
                    {
                        id:lt_view
                        width: parent.width - 10
                        height: parent.height - 2
                        boundsBehavior: Flickable.StopAtBounds
                        spacing: 8
                        clip: true
                        Keys.onUpPressed: indicatorbar.decrease()
                        Keys.onDownPressed: indicatorbar.increase()
                        anchors
                        {
                            verticalCenter: parent.verticalCenter
                            horizontalCenter: parent.horizontalCenter
                        }
                        ScrollBar.vertical: ScrollBar
                        {
                            id: indicatorbar
                            opacity: 0
                            active: true
                            width: 16
                            stepSize: 1 / lt_view.count
                            anchors
                            {
                                top: lt_view.top
                                right: lt_view.right
                            }
                        }
                        Rectangle
                        {
                            id: backScroll
                            visible: if ( lt_view.count > 8) {true} else {false}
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
                                gradient: Gradient
                                {
                                    GradientStop
                                    {
                                        position: 0.14;
                                        color: mainVM.colorConfigVM.color2;
                                    }
                                    GradientStop
                                    {
                                        position: 0.5;
                                        color: mainVM.colorConfigVM.color3;
                                    }
                                    GradientStop
                                    {
                                        position: 0.860;
                                        color: mainVM.colorConfigVM.color2;
                                    }
                                }
                                height: indicatorbar.size * lt_view.height
                                y: indicatorbar.position * lt_view.height
                                border.color: mainVM.colorConfigVM.color5
                                border.width: 1.5
                                anchors.horizontalCenter: backScroll.horizontalCenter
                            }
                        }
                        model: subtstScr.testResultGroup.Tests

                        delegate: Rectangle
                        {
                            id:rec_error
                            width: lt_view.width - 30
                            height: 40
                            radius: 16
                            color: mainVM.colorConfigVM.color1
                            border.color: mainVM.colorConfigVM.color5
                            border.width: 2

                            RadioDelegate
                            {
                                id: radio
                                checked: item.checked
                                ButtonGroup.group: buttonGroup
                                opacity: 0
                                onCheckedChanged:
                                {
                                    if (radio.checked)
                                    {
                                        //txt_feedbackErrors.text = item.errorDescription;
                                        subtstScr.testResultItemError = item;

                                        backtxt_select.opacity = 0;
                                        ltView_Feedback.opacity = 1;
                                        shapechanfroA.opacity = 1
                                        shapechanfroB.opacity = 1
                                        rec_error.opacity = 0.5;
                                        txt_sugRepName.text = item.name;
                                        txt_sugRepName.visible = true;
                                        btn_Sugest.visible = false;
                                        btn_Sugest.opacity = 1
                                    }
                                    else
                                    {
                                        backtxt_select.opacity = 1 ;
                                        ltView_Feedback.opacity = 0;
                                        shapechanfroA.opacity = 0
                                        shapechanfroB.opacity = 0
                                        rec_error.opacity = 1;
                                        txt_sugRepName.visible = false;
                                        btn_Sugest.visible = false;
                                        btn_Sugest.opacity = 0
                                    }
                                }
                            }

                            Button
                            {
                                id:btn_error
                                display: AbstractButton.IconOnly
                                icon.source: item.icon
                                icon.color: item.color
                                icon.height: 20
                                icon.width: item.iconWidth
                                hoverEnabled: false
                                background: Rectangle
                                {
                                    color: "transparent"
                                    anchors.fill: btn_error
                                }
                                anchors
                                {
                                    left: rec_error.left
                                    verticalCenter: rec_error.verticalCenter
                                    leftMargin: 8
                                }
                            }

                            Text
                            {
                                id: txt_testpar1
                                text: item.name
                                font.bold: false
                                font.pixelSize: 20
                                color: mainVM.colorConfigVM.color4
                                anchors
                                {
                                    left: rec_error.left
                                    leftMargin: btn_error.icon.width + 24
                                    verticalCenter: parent.verticalCenter
                                }
                            }
                            MouseArea
                            {
                                id: buttonArea
                                anchors.fill: rec_error
                                onClicked:
                                {
                                    radio.checked = !radio.checked
                                }
                            }
                        }//delegate
                    } // listview
                }
                //------------------------------------------------------------------------------------- Retangulo Detalhamento de Erros
                Rectangle
                {
                    id: rect_Griderr
                    color: "transparent"
                    Layout.fillHeight: true
                    Layout.fillWidth: true

                    //---------------------------------------------------------- UpSquare
                    Rectangle
                    {
                        id: rec_backFeedback
                        color: mainVM.colorConfigVM.color5
                        border.color: mainVM.colorConfigVM.color3
                        border.width: 3
                        radius: 16
                        height: rect_Griderr.height
                        anchors
                        {
                            right: parent.right
                            left: parent.left
                        }
                        Shape
                        {
                            id:shapechanfroA
                            opacity: 0
                            ShapePath
                            {
                                strokeWidth: 3.7
                                strokeColor: mainVM.colorConfigVM.color3
                                fillColor: "transparent"
                                capStyle: ShapePath.RoundCap
                                startX: 67; startY: rec_backFeedback.height - 1.5
                                PathLine { x: 67;                               y: rec_backFeedback.height -1.5 }
                                PathLine { x: 120;                              y: rec_backFeedback.height - 30 }
                                PathLine { x: rec_backFeedback.width - 120;     y: rec_backFeedback.height - 30 }
                                PathLine { x: rec_backFeedback.width - 67;      y: rec_backFeedback.height - 1.5 }
                            }
                            Behavior on opacity
                            {
                                NumberAnimation
                                {
                                    easing.type: Easing.Linear
                                    duration: opacityDuration
                                }
                            }
                        }
                        Shape
                        {
                            id:shapechanfroB
                            opacity: 0
                            ShapePath
                            {
                                strokeWidth: 3
                                strokeColor: mainVM.colorConfigVM.color2
                                fillColor: mainVM.colorConfigVM.color1
                                capStyle: ShapePath.RoundCap
                                startX: 70; startY: rec_backFeedback.height
                                PathLine { x: 70; y: rec_backFeedback.height }
                                PathLine { x: 120; y: rec_backFeedback.height - 27 }
                                PathLine { x: rec_backFeedback.width - 120; y: rec_backFeedback.height - 27 }
                                PathLine { x: rec_backFeedback.width - 70; y: rec_backFeedback.height }

                            }
                            Behavior on opacity
                            {
                                NumberAnimation
                                {
                                    easing.type: Easing.Linear
                                    duration: opacityDuration
                                }
                            }
                        }
                        Text
                        {
                            id: txt_sugRepName
                            height: 18
                            width: 200
                            font.pixelSize: 15  // Acelerômetro e Giroscópio
                            horizontalAlignment: Text.AlignHCenter
                            verticalAlignment: Text.AlignVCenter
                            font.family: "Roboto"
                            color: mainVM.colorConfigVM.color4
                            elide: Text.ElideRight
                            anchors
                            {
                                bottom: rec_backFeedback.bottom
                                bottomMargin: 5
                                horizontalCenter: rec_backFeedback.horizontalCenter
                            }
                        }
                        Rectangle
                        {
                            id: rect_FeedbackText
                            width: 300
                            height: 30
                            color: "transparent"
                            radius: height/2
                            anchors
                            {
                                horizontalCenter: rec_backFeedback.horizontalCenter
                                top: rec_backFeedback.top
                                topMargin: 12
                            }
                            Text
                            {
                                id: txt_sugRep
                                text: qsTr("Dados de Erros")
                                font.pixelSize: 26
                                horizontalAlignment: Text.AlignHCenter
                                verticalAlignment: Text.AlignVCenter
                                font.family: "Roboto Medium"
                                color: mainVM.colorConfigVM.color4
                                anchors.fill: parent
                            }
                        }

                        property var sugestRepair: [
                            "0",
                            "EXEMPLO: \nVerifique a tensão da saída CCCC; \nTroque o componente AAAA pelo XXXX; \nRefaça o teste.",]

                        Rectangle
                        {
                            color: "transparent"//"#111113" //"#EBEBED"
                            radius: 16
                            anchors
                            {
                                left: parent.left
                                leftMargin: 10
                                right: parent.right
                                rightMargin: 10
                                bottom: parent.bottom
                                bottomMargin: 10
                                top: parent.top
                                topMargin: 50
                            }

                            Rectangle
                            {
                                id: backtxt_select
                                opacity: 1
                                color: "transparent"//mainVM.colorConfigVM.color1
                                border.color: mainVM.colorConfigVM.color2
                                border.width: 3
                                radius: 32
                                height: 64
                                anchors
                                {
                                    verticalCenter: parent.verticalCenter
                                    horizontalCenter: parent.horizontalCenter
                                    verticalCenterOffset: -8
                                    left: parent.left
                                    leftMargin: 62
                                }
                                Behavior on opacity
                                {
                                    NumberAnimation
                                    {
                                        easing.type: Easing.Linear
                                        duration: opacityDuration
                                    }
                                }

                                Text
                                {
                                    id: txt_select
                                    text: qsTr("Selecione um Teste")
                                    font.italic: true
                                    font.pixelSize: 28
                                    horizontalAlignment: Text.AlignHCenter
                                    verticalAlignment: Text.AlignVCenter
                                    font.family: "Roboto"
                                    color: mainVM.colorConfigVM.color4
                                    anchors.centerIn: parent
                                }
                            }
                            ListView
                            {
                                id: ltView_Feedback
                                boundsBehavior: Flickable.StopAtBounds
                                opacity: 0
                                spacing: 8
                                clip: true
                                width: parent.width - 20
                                height: 232
                                Keys.onUpPressed: indicatorbar2.decrease()
                                Keys.onDownPressed: indicatorbar2.increase()
                                anchors
                                {
                                    top: parent.top
                                    topMargin: 8
                                    horizontalCenter: parent.horizontalCenter
                                }
                                Behavior on opacity
                                {
                                    NumberAnimation
                                    {
                                        easing.type: Easing.Linear
                                        duration: opacityDuration
                                    }
                                }
                                ScrollBar.vertical: ScrollBar
                                {
                                    id: indicatorbar2
                                    opacity: 0
                                    active: true
                                    width: 16
                                    stepSize: 1 / ltView_Feedback.count
                                    anchors
                                    {
                                        top: ltView_Feedback.top
                                        right: ltView_Feedback.right
                                    }
                                }
                                Rectangle
                                {
                                    id: backScroll2
                                    visible: if ( ltView_Feedback.count > 5) {true} else {false}
                                    width: indicatorbar2.width
                                    color: mainVM.colorConfigVM.color1
                                    anchors.fill: indicatorbar2
                                    radius: width/2
                                    border.color: mainVM.colorConfigVM.color5
                                    border.width: 2
                                    Rectangle
                                    {
                                        id: backScrollIndicator2
                                        width: backScroll2.width - 0
                                        color: mainVM.colorConfigVM.color5
                                        radius: width/2
                                        gradient: Gradient
                                        {
                                            GradientStop
                                            {
                                                position: 0.14;
                                                color: mainVM.colorConfigVM.color2;
                                            }
                                            GradientStop
                                            {
                                                position: 0.5;
                                                color: mainVM.colorConfigVM.color3;
                                            }
                                            GradientStop
                                            {
                                                position: 0.860;
                                                color: mainVM.colorConfigVM.color2;
                                            }
                                        }
                                        height: indicatorbar2.size * ltView_Feedback.height
                                        y: indicatorbar2.position * ltView_Feedback.height
                                        border.color: mainVM.colorConfigVM.color5
                                        border.width: 1.5
                                        anchors.horizontalCenter: backScroll2.horizontalCenter
                                    }
                                }
                                //model: subtstScr.testResultGroup.Tests.ItemError //item.errorDescription
                                model: subtstScr.testResultItemError.ItemError
                                delegate: Rectangle
                                {
                                    id:rec_error2
                                    width: if ( backScroll2.visible === true) {ltView_Feedback.width - 30} else {ltView_Feedback.width}
                                    height: 40
                                    radius: 16
                                    color: mainVM.colorConfigVM.color1
                                    border.color: mainVM.colorConfigVM.color2
                                    border.width: 3

                                    Text
                                    {
                                        id: txt_feedbackErrors
                                        font.pixelSize: 19
                                        color: mainVM.colorConfigVM.color4
                                        width: parent.width - 32
//                                        text: "errorDescription.index + - + errorDescription.text"
                                        text: item.channel
                                        elide: Text.ElideRight
                                        anchors
                                        {
                                            verticalCenter: parent.verticalCenter
                                            left: parent.left
                                            leftMargin: 16
                                        }
                                    }
                                    MouseArea
                                    {
                                        id: txtbuttonArea
                                        anchors.fill: txt_feedbackErrors
                                        onClicked:
                                        {
                                            subtstScr.channelErrorClicked(item)
                                        }
                                    }
                                }
                            }
                            TesterButton
                            {
                                id: btn_Sugest
                                width: parent.width - 80
                                visible: false
                                testerButtonIcon: "qrc:/Icones/tool.svg"
                                anchors {
                                    horizontalCenter: parent.horizontalCenter
                                    top: ltView_Feedback.bottom
                                    topMargin: 8
                                    bottom: parent.bottom
                                    bottomMargin: 29
                                }
                                testerButtonText: qsTr(" Sugestões de Reparo")
                                //enabled: mainVM.finishProductButtonEnable
                                enabled: false
                                onTesterButtonClicked:
                                {
                                    subtstScr.sugestRepairClicked(subtstScr.testResultItemError)
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}

