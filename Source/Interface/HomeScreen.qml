import QtQuick 2.7
import QtQuick.Controls 2.0
import QtQuick.Layouts 1.3
import QtQuick.Shapes 1.1


Item
{
    id: telahome
    width: 1024
    height: 600

    signal maintenanceClicked
    signal startTestClicked
    signal errorListClicked

    property int stop: 0


    Connections {
        target: mainVM  // Especifica o objeto que emite o sinal

        // Conecta o sinal signalChangeColors ao requestPaint()
        function onSignalChangeColors() {
            canvas.requestPaint(); // Chama requestPaint() do seu Canvas
        }
    }

    Keys.onPressed: function(event) {
        if (event.key === Qt.Key_Return || event.key === Qt.Key_Enter || event.key === Qt.Key_Tab) {
            btn_ok.clicked();
        }
    }

//  DASH PRINCIPAL
//-------------------------------------------------------------------------------------

    Rectangle   {
        id: dash_hmscr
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

//-------------------------------------------------------------------------------------   "Teste de Acelerometro e Giroscopio"

        Rectangle {
            id: rect_titleback
            width: 600
            height: 54
            color: mainVM.colorConfigVM.color1
            radius: height/2
            anchors{
                horizontalCenter: parent.horizontalCenter
                top: parent.top
                topMargin: 30.5
            }
            Text {
                id: txt_TesteCompleto
                y: 0
                width: 1004
                height: 44
                text: qsTr("Teste de Acelerômetro e Giroscópio")
                horizontalAlignment: Text.AlignHCenter
                verticalAlignment: Text.AlignVCenter
                font {
                    pixelSize: 35
                    family: "Roboto Medium"
                    italic: true
                }
                color: mainVM.colorConfigVM.color4
                anchors.fill: parent
            }
        }

//-------------------------------------------------------------------------------------   Porta COM Braco Robotico

        Rectangle {
            id: rec_connect_robo
            width: rect_acompam.width/2 - 5
            height: 50
            border.width: 2
            color: "#EBEBED"
            border.color: mainVM.colorConfigVM.color5
            radius: 16
            visible: true//mainVM.m_connectToRobotVisible
            anchors {
                leftMargin: 0
                left: rect_acompam.left
                bottom: rect_acompam.top
                bottomMargin: 15
            }
            Text {
                id: txtSelectComRobo
                text: qsTr("Porta COM Robô:")
                horizontalAlignment: Text.AlignHLeft
                verticalAlignment: Text.AlignVCenter
                fontSizeMode: Text.HorizontalFit
                textFormat: Text.StyledText
                minimumPixelSize: 10
                color: "black"
                width: 190
                font {
                    pixelSize: 22
                    styleName: "Normal"
                    family: "Roboto"
                }
                anchors {
                    left: parent.left
                    leftMargin: 30
                    verticalCenter: parent.verticalCenter
                    // right :parent.horizontalCenter
                }

            }
            Text {
                id: txtCOMRobo
                text: mainVM.textCOMRobot
                horizontalAlignment: Text.AlignHLeft
                verticalAlignment: Text.AlignVCenter
                color: "black"
                font {
                    pixelSize: 22
                    styleName: "Normal"
                    family: "Roboto"
                }
                anchors {
                    left: txtSelectComRobo.right
                    leftMargin: 30
                    verticalCenter: parent.verticalCenter
                }
            }
            Button {
                id: iconCOMRobo
                width: 45
                height: 45
                background: Rectangle{
                    color: "transparent"
                    anchors.fill: iconCOMRobo
                }
                icon {
                    source: mainVM.iconCOMRobot
                    color: mainVM.iconColorCOMRobot
                    height: 28
                    width: 28
                }
                anchors {
                    right: parent.right
                    rightMargin: 15
                    verticalCenter: parent.verticalCenter
                }
            }
        }

//-------------------------------------------------------------------------------------   Porta COM FT700

        Rectangle {
            id: rec_connect_vcu
            width: rect_acompam.width/2 - 5
            height: 50
            border.width: 2
            color: "#EBEBED"
            border.color: mainVM.colorConfigVM.color5
            radius: 16
            visible: true//mainVM.m_connectToVCUVisible
            anchors {
                leftMargin: 10
                left: rec_connect_robo.right
                bottom: rect_acompam.top
                bottomMargin: 15
            }
            Text {
                id: txtSelectComFT
                text: qsTr("Porta COM FT700:")
                horizontalAlignment: Text.AlignHLeft
                verticalAlignment: Text.AlignVCenter
                fontSizeMode: Text.HorizontalFit
                textFormat: Text.StyledText
                minimumPixelSize: 10
                color: "black"
                width: 190
                font {
                    pixelSize: 22
                    styleName: "Normal"
                    family: "Roboto"
                }
                anchors {
                    left: parent.left
                    leftMargin: 30
                    verticalCenter: parent.verticalCenter
                }
            }
            Text {
                id: txtCOMFT700
                text: mainVM.textCOMFT700
                horizontalAlignment: Text.AlignHLeft
                verticalAlignment: Text.AlignVCenter
                color: "black"
                font {
                    pixelSize: 22
                    styleName: "Normal"
                    family: "Roboto"
                }
                anchors {
                    left: txtSelectComFT.right
                    leftMargin: 30
                    verticalCenter: parent.verticalCenter
                }
            }
            Button {
                id: iconCOMFT700
                width: 46
                height: 45
                background: Rectangle{
                    color: "transparent"
                    anchors.fill: iconCOMFT700
                }
                icon {
                    source: mainVM.iconCOMFT700
                    color: mainVM.iconColorCOMFT700
                    height: 28
                    width: 28
                }
                anchors {
                    right: parent.right
                    rightMargin: 15
                    verticalCenter: parent.verticalCenter
                }
            }
        }

//-------------------------------------------------------------------------------------   Tela de Acompanhamento

        Rectangle {
            id: rect_acompam
            width: 905
            height: 64
            color: mainVM.colorConfigVM.textBoxColor
            visible: true
            radius: 16
            border.width: 2
            border.color: mainVM.colorConfigVM.color5
            anchors {
                horizontalCenter: parent.horizontalCenter
                top: rect_titleback.bottom
                topMargin: 80
            }
            Behavior on color {
                ColorAnimation {
                    easing.type: Easing.Linear
                    duration: 200
                }
            }

            Text{
                id: txt_acomp;
                horizontalAlignment: Text.AlignHCenter
                verticalAlignment: Text.AlignVCenter
                text: mainVM.textBoxPrincipal
                color: "black"
                font {
                    pixelSize: 25
                    styleName: "Normal"
                    family: "Roboto"
                }
                anchors{
                    horizontalCenter: parent.horizontalCenter
                    verticalCenter: parent.verticalCenter
                }
            }
        }

//-------------------------------------------------------------------------------------   Barra de Progresso
        Rectangle
        {
            id: rect_backprogress
            width: rect_acompam.width
            height: 54
            color: mainVM.colorConfigVM.color3
            radius: height/2
            border.width: 2
            border.color: mainVM.colorConfigVM.color5
            anchors {
                // horizontalCenter:  parent.horizontalCenter
                top: rect_acompam.bottom
                topMargin: 20
                left: rect_acompam.left
            }
            ProgressBar {
                id: progressBar
                // value: mainVM.ProgressBarValue
                value: mainVM.secondProgressBarValue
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
                    width: rect_backprogress.width/100 * progressBar.value + 0.1
                    height: 54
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
                color: "#2b2b2b"
                font {
                    pixelSize: 40
                    family: "Segoe UI"
                    italic: true
                    bold: true
                }
                horizontalAlignment: Text.AlignHCenter
                verticalAlignment: Text.AlignVCenter
                anchors{
                    verticalCenter: parent.verticalCenter
                    horizontalCenter: progressBar.horizontalCenter
                    horizontalCenterOffset: 35
                }
            }
        }

//-------------------------------------------------------------------------------------   Barra de progresso secundária

        Rectangle {
            id: rect_backprogress2
            width: height
            height: 54
            color: "transparent"
            visible: false
            anchors {
                top: rect_backprogress.top
                left: rect_backprogress.right
                leftMargin: 8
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
                color:  mainVM.colorConfigVM.color3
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

                        ctx.reset()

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

        Button {
            id:btn_iniciar
            display: AbstractButton.TextBesideIcon
            visible: mainVM.startButtonVisible
            // visible: true
            enabled: mainVM ? mainVM.startButtonEnable : false
            width: 250
            height: 50
            icon {
                source: "qrc:/Icones/play.svg"
                color: mainVM.colorConfigVM.color4
                height: 29
                width: 25
            }
            text: qsTr("   Iniciar")
            font {
                pixelSize: 25
                styleName: "Normal"
                family: "Roboto Medium"
            }
            palette {
                buttonText: mainVM.colorConfigVM.color4
            }
            background: Rectangle {
                color: mainVM.colorConfigVM.color3
                radius: 16
                border.width: 2
                border.color: mainVM.colorConfigVM.color5
            }
            anchors {
                top: rec_qr.bottom
                topMargin: 15
                horizontalCenter: rec_qr.horizontalCenter
            }
            hoverEnabled: false
            onClicked: {
                mainVM.slot_TesteStateMachine_Start()
                mainVM.slot_CompleteTest()
            }
            onPressed: {
                opacity = 0.6
            }
            onReleased: {
                opacity = 1
            }
        }

//-------------------------------------------------------------------------------------   Botão Cancelar

        Button {
            id:btn_cancel
            display: AbstractButton.TextBesideIcon
            visible: mainVM.cancelButtonVisible
            enabled: mainVM ? mainVM.cancelButtonEnable : false
            opacity: mainVM.cancelButtonOpacity
            width: 250
            height: 50
            icon {
                source: "qrc:/Icones/cancel.svg"
                color: mainVM.colorConfigVM.color4
                height: 29
                width: 23
            }
            text: qsTr("  Cancelar")
            font {
                pixelSize: 25
                styleName: "Normal"
                family: "Roboto Medium"
            }
            palette {
                buttonText: mainVM.colorConfigVM.color4
            }
            background: Rectangle {
                color: mainVM.colorConfigVM.color3
                radius: 16
                border.width: 2
                border.color: mainVM.colorConfigVM.color5
            }
            anchors {
                top: rec_qr.bottom
                topMargin: 15
                horizontalCenter: rec_qr.horizontalCenter
            }
            hoverEnabled: false
            onClicked: {
                mainVM.slot_CancelButtonClicked()
            }
            onPressed: {
                mainVM.cancelButtonOpacity = 0.6
                //opacity = 0.6
            }
            // onReleased: {
            //     opacity = 1
            // }
        }

//-------------------------------------------------------------------------------------   Botão Finalizar
        Button {
            id: btn_finalizar_produto
            display: AbstractButton.TextBesideIcon
            visible: mainVM.finishProductButtonVisible
            // visible: true
            width: 250
            height: 50
            icon {
                source: "qrc:/Icones/check.svg"
                color: mainVM.colorConfigVM.color4
                height: 29
                width: 23
            }
            text: qsTr("   Finalizar")
            font {
                pixelSize: 25
                styleName: "Normal"
                family: "Roboto Medium"
            }
            palette {
                buttonText: mainVM.colorConfigVM.color4
            }
            background: Rectangle {
                color: mainVM.colorConfigVM.color3
                radius: 16
                border.width: 2
                border.color: mainVM.colorConfigVM.color5
            }
            anchors {
                right: btn_reiniciar.left
                rightMargin: 15
                verticalCenter: btn_reiniciar.verticalCenter
            }
            hoverEnabled: false
            enabled: mainVM ? mainVM.finishProductButtonEnable : false
            onClicked: {
                mainVM.slot_finishProductButtonClicked()
                txt_qr.forceActiveFocus()
            }
            onPressed: {
                opacity = 0.6
            }
            onReleased: {
                opacity = 1
            }
        }

//-------------------------------------------------------------------------------------   Botão Reiniciar
        Button {
            id:btn_reiniciar
            display: AbstractButton.TextBesideIcon
            visible: mainVM.resetButtonVisible
            // visible: true
            width: 250
            height: 50
            icon {
                source: "qrc:/Icones/rotateArrow.svg"
                color: mainVM.colorConfigVM.color4
                height: 29
                width: 29
            }
            text: qsTr("   Reiniciar")
            font {
                pixelSize: 25
                styleName: "Normal"
                family: "Roboto Medium"
            }
            palette {
                buttonText: mainVM.colorConfigVM.color4
            }
            background: Rectangle {
                color: mainVM.colorConfigVM.color3
                radius: 16
                border.width: 2
                border.color: mainVM.colorConfigVM.color5
            }
            anchors {
                top: rec_qr.bottom
                topMargin: 15
                horizontalCenter: rec_qr.horizontalCenter
            }
            hoverEnabled: false
            onClicked: {
                mainVM.slot_TesteStateMachine_ResetButton()
            }
            onPressed: {
                opacity = 0.6
            }
            onReleased: {
                opacity = 1
            }
        }

//-------------------------------------------------------------------------------------   Botão Lista de Erros
        Button {
            id:btn_feedback
            display: AbstractButton.TextBesideIcon
            visible: mainVM.errorListButtonVisible
            width: 250
            height: 50
            icon {
                source: "qrc:/Icones/list.svg"
                color: mainVM.colorConfigVM.color4
                height: 29
                width: 29
            }
            text: qsTr("   Lista de Erros")
            font {
                pixelSize: 25
                styleName: "Normal"
                family: "Roboto Medium"
            }
            palette {
                buttonText: mainVM.colorConfigVM.color4
            }
            background: Rectangle {
                color: mainVM.colorConfigVM.color3
                radius: 16
                border.width: 2
                border.color: mainVM.colorConfigVM.color5
            }
            anchors {
                left: btn_reiniciar.right
                leftMargin: 15
                verticalCenter: btn_reiniciar.verticalCenter
            }
            hoverEnabled: false
            onClicked: {
                telahome.errorListClicked()
            }
            onPressed: {
                opacity = 0.6
            }
            onReleased: {
                opacity = 1
            }
        }

//-------------------------------------------------------------------------------------   Botão Testes Parciais
        Button {
            id:btn_man
            display: AbstractButton.TextBesideIcon
            visible: mainVM.partialTestButtonVisible
            width: 250
            height: 50
            icon {
                source: "qrc:/Icones/tool.svg"
                color: mainVM.colorConfigVM.color4
                height: 29
                width: 29
            }
            text: qsTr("  Testes Parciais")
            font {
                pixelSize: 25
                styleName: "Normal"
                family: "Roboto Medium"
            }
            palette {
                buttonText: mainVM.colorConfigVM.color4
            }
            background: Rectangle {
                color: mainVM.colorConfigVM.color3
                radius: 16
                border.width: 2
                border.color: mainVM.colorConfigVM.color5
            }
            anchors{
                right: rect_acompam.right
                bottom: parent.bottom
                bottomMargin: 15
            }
            hoverEnabled: false
            onClicked: {
                telahome.maintenanceClicked()
            }
            onPressed: {
                opacity = 0.6
            }
            onReleased: {
                opacity = 1
            }
        }

//-------------------------------------------------------------------------------------   Input QrCode
        Rectangle {
            id: rec_qr
            width: 500
            height: 54
            border.width: 2
            border.color: mainVM.colorConfigVM.colorAux3
            radius:16
            color: mainVM.productReadVM.rectangleTextInputColor
            visible: mainVM.productReadVM.textInputVisible
            // visible: false
            anchors {
                horizontalCenter: parent.horizontalCenter
                top: rect_backprogress.bottom
                topMargin: 15
            }
            TextInput {
                id: txt_qr
                enabled: mainVM && mainVM.productReadVM ? mainVM.productReadVM.textInputEnabled : false
                text: mainVM.productReadVM.qrCode
                focus: true
                font.pixelSize : 22
                horizontalAlignment: Text.AlignLeft
                verticalAlignment: Text.AlignVCenter
                font.styleName: "Normal"
                font.family: "Roboto"
                color: "black"
                inputMethodHints: Qt.ImhHiddenText
                echoMode: TextInput.Normal //EchoOnEdit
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
//-------------------------------------------------------------------------------------   Botão Refresh
        Button {
            id: btn_refresh
            display: AbstractButton.IconOnly
            visible: mainVM.productReadVM.buttonOkVisible
            enabled: mainVM && mainVM.productReadVM ? mainVM.productReadVM.buttonOkEnabled : false
            icon {
                source: "qrc:/Icones/rotateArrow.svg"
                color: mainVM.colorConfigVM.color4
                height: 29
                width: 29
            }
            background: Rectangle {
                color: "transparent"
            }
            anchors {
                left: rec_qr.right
                bottom: rec_qr.bottom
                bottomMargin: 6
            }
            hoverEnabled: false
            onClicked: {
                mainVM.productReadVM.refreshButtonClicked()
                btn_ok.oppacity = 1
                txt_qr.activeFocus()
            }
            onPressed: {
                opacity = 0.6
            }
            onReleased: {
                opacity = 1
            }
        }
//-------------------------------------------------------------------------------------   Botão OK Ler Produto
        Button {
            id:btn_ok
            display: AbstractButton.TextBesideIcon
            visible: mainVM.productReadVM.buttonOkVisible
            // visible: false
            width: 120
            height: 54
            icon {
                source: "qrc:/Icones/check1.svg"
                height: 29
                width: 29
            }
            text: qsTr(" OK")
            font {
                pixelSize: 26
                styleName: "Normal"
                family: "Roboto Medium"
            }
            palette {
                buttonText: mainVM.colorConfigVM.color4
            }
            background: Rectangle {
                color: mainVM.colorConfigVM.color3
                radius: 16
                border.width: 2
                border.color: mainVM.colorConfigVM.colorAux3
            }
            anchors {
                horizontalCenter: rec_qr.horizontalCenter
                verticalCenter: btn_reiniciar.verticalCenter
            }
            hoverEnabled: false
            enabled: mainVM && mainVM.productReadVM ? mainVM.productReadVM.buttonOkEnabled : false
            onClicked: {
                mainVM.slot_CompleteTest()
                mainVM.productReadVM.qrCode = txt_qr.text
                mainVM.productReadVM.okCompleteTestButtonClicked()
            }
            onPressed: {
                opacity = 0.6
            }
            onReleased: {
                opacity = 1
            }
        }
//-------------------------------------------------------------------------------------   Mensagem Falhas
        Rectangle {
            id: rec_inf
            width: 905
            height: 64
            color: mainVM.productReadVM.rectangleInfoColor
            visible: mainVM.productReadVM.rectangleInfoVisible
            radius:16
            border.width: 2
            border.color: mainVM.colorConfigVM.colorAux3
            anchors {
                horizontalCenter: parent.horizontalCenter
                top: rect_titleback.bottom
                topMargin: 80
            }
            Text {
                id: txt_inf
                horizontalAlignment: Text.AlignHCenter
                verticalAlignment: Text.AlignVCenter
                color: mainVM.productReadVM.textInfoColor
                text: mainVM.productReadVM.textInfo
                font {
                    pixelSize: 25
                    styleName: "Normal"
                    family: "Roboto"
                }
                anchors{
                    horizontalCenter: parent.horizontalCenter
                    verticalCenter: parent.verticalCenter
                }
            }
        }
    }
}
