import QtQuick 2.15
import QtQuick.Controls 2.0
import QtQuick.Layouts 1.3
import QtQuick.Shapes 1.15

Item
{
    id: telaMan
    height: 600
    width: 1024
    visible: true

    signal manBackClicked
    signal iniciarClicked
    signal errorListClicked
    signal checkboxClicked(int index)
    signal readSerialscrClicked

    property int stop: 0
    property int lines: 6


    Connections {
        target: mainVM  // Especifica o objeto que emite o sinal

        // Conecta o sinal signalChangeColors ao requestPaint()
        onSignalChangeColors: {
            canvas.requestPaint(); // Chama requestPaint() do seu Canvas
        }
    }

//  DASH PRINCIPAL
//------------------------------------------------------------------------------------- Dash Principal

    Rectangle   {
        id: dash_manscr
        x: 8
        y: 74
        width: 1008
        height: 518
        color: mainVM.colorConfigVM.color2
        radius: 5
        border.width: 2
        border.color: mainVM.colorConfigVM.color1
        anchors{
            centerIn: parent
            verticalCenterOffset: -height/2 - 8
            horizontalCenterOffset: -width/2 - 8
        }

//-------------------------------------------------------------------------------------   Chanfros

        Shape {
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
        Shape {
            id:shapechanfroR
            opacity: 1
            ShapePath {
                strokeWidth: 0.01
                strokeColor: "transparent"
                fillColor: mainVM.colorConfigVM.color1
                capStyle: ShapePath.RoundCap
                PathLine { x: 1008; y: 50 }
                PathLine { x: 974; y: 115 }
                PathLine { x: 974; y: 403 }
                PathLine { x: 1008; y: 468 }
                PathLine { x: 1008; y: 50 }

            }
        }

//-------------------------------------------------------------------------------------   "Testes Parciais"

        Rectangle {
            id: rect_titleback
            color: mainVM.colorConfigVM.color1
            radius: height/2
            anchors{
                top: rec_feedback.top
                right: rec_finalizar_produto.left
                rightMargin: 30
                left: rect_backprogress.left
                bottom: rect_backprogress.top
                bottomMargin: 8
            }
            Button{
                width: height
                height: parent.height
                anchors{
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
            Button{
                width: height
                height: parent.height
                anchors{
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
            Text {
                id: txt_TestesParciais
                y: 0
                width: 1004
                height: 44
                text: qsTr("Testes Parciais")
                font.pixelSize: 30
                horizontalAlignment: Text.AlignHCenter
                verticalAlignment: Text.AlignVCenter
                font.family: "Roboto Medium"
                font.italic: true
                color: mainVM.colorConfigVM.color4
                anchors.fill: parent
            }
        }

//-------------------------------------------------------------------------------------   Tela de Acompanhamento
        Rectangle {
            id: rect_acompam
            height: 46
            color: mainVM.colorConfigVM.textBoxColor
            radius: 16
            border.width: 2
            border.color: mainVM.colorConfigVM.color5
            anchors {
                horizontalCenter: dash_manscr.horizontalCenter
                bottom: gridbackground.top
                bottomMargin: 3
                left: gridbackground.left
            }
            Behavior on color {
                ColorAnimation {
                    easing.type: Easing.Linear
                    duration: 200
                }
            }

            Text{
                id: txt_acomp;
                x: 130
                y: 35
                font.pixelSize: 21
                horizontalAlignment: Text.AlignHCenter
                verticalAlignment: Text.AlignVCenter
                font.styleName: "Normal"
                font.family: "Roboto"
                color: "black"
                text: mainVM.textBoxPrincipal
                anchors.fill: parent
                anchors{
                    horizontalCenter: rect_acompam.horizontalCenter
                    verticalCenter: rect_acompam.verticalCenter
                }
            }
        }

//-------------------------------------------------------------------------------------   Barra de Progresso
        Rectangle
        {
            id: rect_backprogress
            //width: 843
            height: 46
            color: mainVM.colorConfigVM.color3
            radius: height/2
            border.width: 2
            border.color: mainVM.colorConfigVM.color5
            anchors {
                left: rect_acompam.left
                bottom: rect_acompam.top
                bottomMargin: 8
                right: rect_backprogress2.left
                rightMargin: 8
            }
            ProgressBar {
                id: progressBar
                value: mainVM.partialTestsProgressBarValue
                layer.smooth: false
                layer.enabled: false
                wheelEnabled: false
                to: 100
                from: 0
                opacity: 1
                height: 0
                width: parent.width
                anchors {
                    horizontalCenter: parent.horizontalCenter
                    verticalCenter: parent.verticalCenter
                }
                background: Rectangle {
                    id: rec_progressBar1
                    color: mainVM.colorConfigVM.progressBarColor
                    border.width: 2
                    border.color: mainVM.colorConfigVM.color5
                    width: rect_backprogress.width/100 * progressBar.value + 0.001
                    height: 46
                    radius: height/2
                    anchors{
                        left: parent.left
                        verticalCenter: parent.verticalCenter
                    }
                    Behavior on width {
                        NumberAnimation {
                            easing.type: Easing.Linear
                            duration: 64
                        }
                    }
                    Behavior on color {
                        ColorAnimation {
                            easing.type: Easing.Linear
                            duration: 200
                        }
                    }
                }
            }

            Text {
                id: txt_barvalue
                width: 100
                height: 70
                text: "<b>" + progressBar.value.toFixed(2) + "%</b>"
                font.family: "Segoe UI"
                font.pixelSize: 40
                horizontalAlignment: Text.AlignHCenter
                verticalAlignment: Text.AlignVCenter
                anchors.horizontalCenterOffset: 35
                font.bold: true
                font.italic: true
                color: "#2b2b2b"
                anchors{
                    verticalCenter: rect_backprogress.verticalCenter
                    horizontalCenter: progressBar.horizontalCenter
                }
            }
        }

//-------------------------------------------------------------------------------------   Barra de progresso secundária

        Rectangle {
            id: rect_backprogress2
            width: height
            height: 46
            color: "transparent"
            anchors{
                top: rect_backprogress.top
                right: rect_acompam.right

            }

            property int lineWidth: 13

            ProgressBar {
                id: progressBar2
                anchors.fill: parent
                value: mainVM.secondProgressBarValue
                from: 0
                to: 100
                opacity: 0

            }

            Rectangle {
                id: circleout
                width: rect_backprogress2.width
                height: width
                radius: width/2
                color: mainVM.colorConfigVM.color3
                anchors.centerIn: parent
                border.width: 2
                border.color: mainVM.colorConfigVM.color5
                Behavior on color {
                    ColorAnimation {
                        easing.type: Easing.Linear
                        duration: 200
                    }
                }

                Rectangle {
                    id: circlein
                    width: rect_backprogress2.width - rect_backprogress2.lineWidth*2
                    height: width
                    radius: width/2
                    color: mainVM.colorConfigVM.color2
                    anchors.centerIn: parent
                    border.width: 2
                    border.color: mainVM.colorConfigVM.color5
                    z: 10
                }

                Canvas {
                    id: canvas                    

                    property real degree: progressBar2.value * 3.6

                    anchors.fill: parent
                    antialiasing: true
                    onDegreeChanged: {
                        requestPaint();
                    }

                    onPaint: {
                        var ctx = getContext("2d");

                        var x = rect_backprogress2.width/2;
                        var y = rect_backprogress2.height/2;

                        var radius = rect_backprogress2.height/2 - rect_backprogress2.lineWidth/2 - 1
                        var startAngle = (Math.PI/180) * (270);
                        var progressAngle = (Math.PI/180) * (270 + degree);

                        ctx.clearRect(0, 0, canvas.width, canvas.height);

                        ctx.lineCap = 'round';

                        ctx.beginPath();
                        ctx.lineWidth = rect_backprogress2.lineWidth-1;
                        ctx.arc(x, y, radius, startAngle, progressAngle);
                        ctx.strokeStyle = mainVM.colorConfigVM.progressBarColor;
                        ctx.stroke();                        
                    }                 
                }
            }
        }


//-------------------------------------------------------------------------------------   Botão Iniciar
        TesterButton
        {
            id: rec_iniciar
            width: 200
            visible: mainVM.startButtonVisible
            testerButtonIcon: "qrc:/Icones/play.svg"
            testerButtonIconWidth: 25
            anchors {
                bottom: rect_backprogress.top
                bottomMargin: 8
                right: rect_backprogress2.right
            }
            testerButtonText: qsTr("   Iniciar")
            onTesterButtonClicked:
            {
                mainVM.slot_TesteStateMachine_Start()
            }
        }

//-------------------------------------------------------------------------------------   Botão Cancelar
        TesterButton
        {
            id: rec_cancel
            visible: mainVM.cancelButtonVisible
            testerButtonIcon: "qrc:/Icones/cancel.svg"
            testerButtonIconWidth: 25
            anchors {
                bottom: rect_backprogress.top
                bottomMargin: 8
                right: rect_backprogress2.right
            }
            testerButtonText: qsTr("   Cancelar")
            onTesterButtonClicked:
            {
                mainVM.slot_CancelButtonClicked()
            }
        }

//-------------------------------------------------------------------------------------   Botão Reiniciar
        TesterButton
        {
            id: rec_reiniciar
            width: 200
            visible: mainVM.resetButtonVisible
            testerButtonIcon: "qrc:/Icones/rotateArrow.svg"
            testerButtonIconWidth: 25
            anchors {
                bottom: rect_backprogress.top
                bottomMargin: 8
                right: rec_feedback.left
                rightMargin: 15
            }
            testerButtonText: qsTr("   Reiniciar")
            onTesterButtonClicked:
            {
                mainVM.slot_TesteStateMachine_ResetButton()
            }
        }

//-------------------------------------------------------------------------------------   Botão Lista de Erros
        TesterButton
        {
            id: rec_feedback
            visible: mainVM.errorListButtonVisible
            testerButtonIcon: "qrc:/Icones/list.svg"
            testerButtonIconWidth: 25
            anchors {
                bottom: rect_backprogress.top
                bottomMargin: 8
                right: rect_backprogress2.right
            }
            testerButtonText: qsTr("  Lista de Erros")
            onTesterButtonClicked:
            {
                telaMan.errorListClicked()
            }
        }

//-------------------------------------------------------------------------------------   Botão Ler Produto
        TesterButton
        {
            id: rec_ler_produto
            width: 380
            visible: mainVM.readProductButtonVisible
            testerButtonIcon: "qrc:/Icones/qrcode.svg"
            testerButtonIconWidth: 25
            anchors {
                bottom: rect_backprogress.top
                bottomMargin: 8
                right: rect_backprogress2.right
            }
            testerButtonText: qsTr("  Ler QR Code do Produto")
            enabled: true
            //enabled: mainVM.productReadVM.readProductButtonEnable
            onTesterButtonClicked:
            {
                mainVM.slot_readProductButtonClicked()
                telaMan.readSerialscrClicked()
            }
        }

//-------------------------------------------------------------------------------------   Botão Finalizar Produto
        TesterButton
        {
            id: rec_finalizar_produto
            width: 200
            visible: mainVM.finishProductButtonVisible
            testerButtonIcon: "qrc:/Icones/check.svg"
            testerButtonIconWidth: 25
            anchors {
                bottom: rect_backprogress.top
                bottomMargin: 8
                right: rec_feedback.left
                rightMargin: 240
            }
            testerButtonText: qsTr("   Finalizar")
            enabled: mainVM.finishProductButtonEnable
            onTesterButtonClicked:
            {
                rect_GridR.visible = false
                mainVM.slot_finishProductButtonClicked()
                //telaMan.readSerialscrClicked()
            }
        }

//  GRIDVIEW
//------------------------------------------------------------------------------------- Grid
        Rectangle{
            id: gridbackground
            color: "transparent"
            radius: 16
            anchors{
                right: dash_manscr.right
                rightMargin: 41
                left: dash_manscr.left
                leftMargin: 41
                bottom: dash_manscr.bottom
                bottomMargin: 41
                top: dash_manscr.top
                topMargin: 180
            }

            ButtonGroup {
                id: buttonGroup
            }

            GridLayout {
                id: grid_tests
                anchors.fill: gridbackground
                columns: 2
                rows: 1
                columnSpacing: 8
                rowSpacing: grid_tests.columnSpacing

                Rectangle {
                    id: rect_GridL
                    color: mainVM.colorConfigVM.color2
                    radius: 16
                    Layout.fillHeight: true
                    Layout.fillWidth: true

                    GridView {
                        id: gridView1
                        anchors.fill: parent
                        cellWidth: (parent.width / Math.ceil(gridView1.count/lines)) //o tamanho da celula é o tamanho do gridview dividido pela quantidade de colunas
                        cellHeight: rect_GridL.height/lines
                        flow: GridView.TopToBottom
                        boundsBehavior: Flickable.StopAtBounds
                        clip: true
                        anchors{
                            verticalCenter: parent.verticalCenter
                            verticalCenterOffset: 8
                            horizontalCenter: parent.horizontalCenter
                        }
                        model: mainVM.testList.Groups

                        delegate: Rectangle {
                            id:rec_cell
                            width: gridView1.cellWidth
                            height: gridView1.cellHeight
                            radius: 0
                            color: "transparent"
                            Rectangle {
                                id: delegateRec
                                radius: 16
                                color: mainVM.colorConfigVM.color1
                                width: gridView1.cellWidth - 5
                                height: gridView1.cellHeight - 5
                                border.color: mainVM.colorConfigVM.color5
                                border.width: 2
                                anchors.centerIn: parent

                                property bool expanded: false

                                CheckDelegate {
                                    id: check_delegate1
                                    checked: item.selected
                                    implicitWidth: 22 *  6 / lines
                                    implicitHeight: 22 *  6 / lines
                                    anchors{
                                        left: parent.left
                                        leftMargin: 10
                                        verticalCenter: parent.verticalCenter
                                    }

                                    indicator: Rectangle {
                                        id: checkbox1
                                        anchors.fill: parent
                                        radius: 5
                                        color: mainVM.colorConfigVM.color2
                                        border.color: mainVM.colorConfigVM.color4
                                        border.width: 2
                                        anchors{
                                            horizontalCenter: check_delegate1.horizontalCenter
                                            verticalCenter: check_delegate1.verticalCenter
                                        }

                                        Rectangle {
                                            width: checkbox1.width - (10 *  6 / lines)
                                            height: checkbox1.height - (10 *  6 / lines)
                                            radius: 2
                                            color: "#17a81a"
                                            visible: check_delegate1.checked
                                            anchors{
                                                horizontalCenter: checkbox1.horizontalCenter
                                                verticalCenter: checkbox1.verticalCenter
                                            }
                                        }
                                    }
                                    background: Rectangle {
                                        implicitWidth: 22 *  6 / lines
                                        implicitHeight: 22 *  6 / lines
                                        visible: false
                                        anchors {
                                            horizontalCenter: checkbox1.horizontalCenter
                                            verticalCenter: checkbox1.verticalCenter
                                        }
                                    }
                                    onCheckedChanged: { // emiitr um sinal para o backend (ou alterar valor de variável para dizer que essa check foi pressionada)
                                        item.selected = checked;
                                        if (checked)
                                        {
                                            txt_testpar1.color = "green";
                                        }
                                        else
                                        {
                                            txt_testpar1.color = mainVM.colorConfigVM.color4
                                        }
                                    }
                                }
                                Button {
                                    id: backradio
                                    z: 20
                                    display: AbstractButton.IconOnly
                                    icon.source: "qrc:/Icones/gear.svg"
                                    icon.color: mainVM.colorConfigVM.color3
                                    icon.height: 20 *  6 / lines
                                    icon.width: 20 *  6 / lines
                                    hoverEnabled: false
                                    background: Rectangle{
                                        color: "transparent"
                                        anchors.fill: backradio
                                    }
                                    anchors {
                                        right: delegateRec.right
                                        verticalCenter: check_delegate1.verticalCenter
                                        verticalCenterOffset: 0
                                    }
                                    visible: if (mainVM.bluetooth === true) {false} else {true}

                                    onClicked: {
                                        radio.checked = !radio.checked

                                        if (radio.checked)
                                        {
                                            backradio.icon.source = "qrc:/Icones/back.svg"
                                            backradio.icon.color = "darkred"
                                        }
                                        else
                                        {
                                            backradio.icon.source = "qrc:/Icones/gear.svg"
                                            backradio.icon.color = mainVM.colorConfigVM.color3
                                        }
                                    }


                                    RadioDelegate {
                                        id: radio
                                        ButtonGroup.group: buttonGroup
                                        anchors.centerIn: parent
                                        width: 0
                                        height: 0
                                        opacity: 0
                                        checked: false

                                        onCheckedChanged:  {
                                            if(checked)
                                            {
                                                rect_GridR.visible = true
                                                lt_view.model = item.Tests
                                            }
                                            else
                                            {
                                                rect_GridR.visible = false
                                                backradio.icon.source = "qrc:/Icones/gear.svg"
                                                backradio.icon.color = mainVM.colorConfigVM.color3
                                            }
                                        }
                                    }
                                }

                                Text {
                                    id: txt_testpar1
                                    text: item.groupName
                                    font.pixelSize: 20 *  6 / lines
                                    width: delegateRec.width - (42 *  6 / lines)
                                    color: mainVM.colorConfigVM.color4
                                    elide: Text.ElideRight
                                    anchors{
                                        left: check_delegate1.right
                                        leftMargin: 30 - check_delegate1.width
                                        verticalCenter: check_delegate1.verticalCenter
                                    }
                                    MouseArea {
                                        id: mouAre_testPar1
                                        anchors.fill: parent
                                        onClicked:
                                        {
                                            check_delegate1.checked = !check_delegate1.checked
                                        }

                                    }
                                }
                            }
                        }
                    }
                }

                Rectangle {
                    id: rect_GridR
                    color: mainVM.colorConfigVM.color1
                    radius: 16
                    width: 320
                    Layout.fillHeight: true
                    visible: false

                    ListView {
                        id: lt_view
                        width: parent.width - 16
                        height: parent.height - 10
                        clip: true
                        spacing: 8
                        Keys.onUpPressed: indicatorbar.decrease()
                        Keys.onDownPressed: indicatorbar.increase()
                        boundsBehavior: Flickable.StopAtBounds
                        anchors{
                            verticalCenter: parent.verticalCenter
                            horizontalCenter: parent.horizontalCenter
                        }
                        ScrollBar.vertical: ScrollBar {
                            id: indicatorbar
                            opacity: 0
                            active: true
                            width: 16
                            stepSize: 1 / lt_view.count
                            anchors{
                                top: lt_view.top
                                right: lt_view.right
                            }
                        }
                        Rectangle{
                            id: backScroll
                            visible: if ( lt_view.count > 6) {true} else {false}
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
                                height: indicatorbar.size * lt_view.height
                                y: indicatorbar.position * lt_view.height
                                border.color: mainVM.colorConfigVM.color5
                                border.width: 1.5
                                anchors.horizontalCenter: backScroll.horizontalCenter
                            }
                        }

                        delegate: Rectangle {
                            id: recListViewTests
                            width: gridView1.cellWidth - 8
                            height: gridView1.cellHeight - 8
                            color: "transparent"

                            CheckDelegate {
                                id: check_delegate2
                                checked: item.selected
                                implicitWidth: 22
                                implicitHeight: 22
                                anchors{
                                    left: parent.left
                                    leftMargin: 10
                                    verticalCenter: parent.verticalCenter
                                }

                                indicator: Rectangle {
                                    id: checkbox2
                                    anchors.fill: parent
                                    radius: 5
                                    color: mainVM.colorConfigVM.color2
                                    border.color: mainVM.colorConfigVM.color4
                                    border.width: 2
                                    anchors{
                                        horizontalCenter: check_delegate2.horizontalCenter
                                        verticalCenter: check_delegate2.verticalCenter
                                    }

                                    Rectangle {
                                        width: checkbox2.width - 10
                                        height: checkbox2.height - 10
                                        radius: 2
                                        color: "#17a81a"
                                        visible: check_delegate2.checked
                                        anchors{
                                            horizontalCenter: checkbox2.horizontalCenter
                                            verticalCenter: checkbox2.verticalCenter
                                        }
                                    }
                                }
                                background: Rectangle {
                                    implicitWidth: 22
                                    implicitHeight: 22
                                    visible: false
                                    anchors {
                                        horizontalCenter: checkbox2.horizontalCenter
                                        verticalCenter: checkbox2.verticalCenter
                                    }
                                }
                                onCheckedChanged: { // emiitr um sinal para o backend (ou alterar valor de variável para dizer que essa check foi pressionada)
                                    item.selected = checked;
                                    if (checked)
                                    {
                                        txt_testpar2.color = "green"
                                    }
                                    else
                                    {
                                        txt_testpar2.color = mainVM.colorConfigVM.color4
                                    }
                                }
                            }

                            Text {
                                id: txt_testpar2
                                text: item.name
                                font.pixelSize: 20
                                color: mainVM.colorConfigVM.color4
                                anchors{
                                    left: check_delegate2.right
                                    leftMargin: 30 - check_delegate2.width
                                    verticalCenter: check_delegate2.verticalCenter
                                }
                                MouseArea {
                                    id: mouAre_testPar2
                                    anchors.fill: parent
                                    onClicked:
                                    {
                                        check_delegate2.checked = !check_delegate2.checked
                                    }
                                }
                            }
                        }
                    }
                }
            }
        } //grid
    } //dash
}//geral
