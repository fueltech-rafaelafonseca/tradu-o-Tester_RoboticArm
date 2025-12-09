import QtQuick 2.0
import QtQuick.Controls 2.0
import QtQuick.Layouts 1.3
import QtQuick.Shapes 1.15


Item
{
    id: telaconfig
    visible: true
    width: 1024
    height: 600

    signal darkmode
    signal switchEnable
    signal wifi
    signal blue
    signal wifiClicked
    signal btClicked
    signal logout



    onDarkmode: timer_Darkmode.start()
    onSwitchEnable: timer_SwitchEnable.start()
    onWifi: timer_WifiStatus.start()
    onBlue: timer_Blue.start()


//  DARKMODE ANIMATION
//------------------------------------------------------------------------------------- Modo Escuro
    Rectangle {
        id:rect_cobertura
        anchors.centerIn: dash_configscr
        width: parent.width*2
        height: parent.height*2
        opacity: 0
        z: 30

    SequentialAnimation {
        id: coberanim
        NumberAnimation {
            target: rect_cobertura
            properties: "opacity"
            to: 1
            duration: 200
        }
        PauseAnimation {
            duration: 100
        }

        NumberAnimation {
            target: rect_cobertura
            properties: "opacity"
            to: 0
            duration: 200
        }
    }
    }

    Timer {
            id: timer_Darkmode
            interval: 300 // Delay in milliseconds
            repeat: false // Whether to repeat the timer or not
            onTriggered: {
                mainVM.colorState()
                telaconfig.switchEnable()
            }
        }
    Timer {
            id: timer_SwitchEnable
            interval: 420 // Delay in milliseconds
            repeat: false // Whether to repeat the timer or not
            onTriggered: {
                switch_Dark.enabled = true
            }
        }
    Timer {
            id: timer_WifiStatus
            interval: 500// Delay in milliseconds
            repeat: false // Whether to repeat the timer or not
            onTriggered: {
                switch_Wifi.enabled = true
                mainVM.wifiState = !mainVM.wifiState
                console.log(" And wifistate is " + mainVM.wifiState);
            }
        }
    Timer {
            id: timer_Blue
            interval: 500// Delay in milliseconds
            repeat: false // Whether to repeat the timer or not
            onTriggered: {
                switch_Blue.enabled = true
                mainVM.bluetooth = !mainVM.bluetooth
                console.log(" And bluetooth is " + mainVM.bluetooth);
            }
        }
//  DASH PRINCIPAL
//-------------------------------------------------------------------------------------

    Rectangle   {
        id: dash_configscr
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



//-------------------------------------------------------------------------------------   "Configurações"

        Rectangle {
            id: rect_titleback
            width: 400
            height: 54
            radius: height/2
            color: mainVM.colorConfigVM.color1
            anchors{
                horizontalCenter: dash_configscr.horizontalCenter
                top: dash_configscr.top
                topMargin: 30.5

            }

            Text {
                id: txt_Configurações
                width: 1004
                height: 44
                text: qsTr("Configurações")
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
            color: mainVM.colorConfigVM.color2
            radius: 16
            anchors{
                right: dash_configscr.right
                rightMargin: 54
                left: dash_configscr.left
                leftMargin: 54
                bottom: dash_configscr.bottom
                bottomMargin: 54
                top: dash_configscr.top
                topMargin: 111
            }

            GridLayout {
                id: grid_configs
                anchors.fill: gridbackground
                columns: 3
                columnSpacing: 8
                rowSpacing: grid_configs.columnSpacing

//------------------------------------------------------------------------------------- Botão DarkTheme
                Rectangle {
                    id: rect_GridL1
                    color: mainVM.colorConfigVM.color1
                    radius: 16
                    Layout.fillHeight: true
                    Layout.fillWidth: true
                    border.width: 2 ;
                    border.color: mainVM.colorConfigVM.color5

                    Rectangle{
                        id: back_dark
                        anchors.centerIn: parent
                        width: height
                        height: 135
                        color: "transparent"

                        Rectangle {
                            id: rec_switchspace
                            width: 105
                            height: 45
                            radius: width/2
                            color: mainVM.colorConfigVM.colorAux1
                            border.width: 2
                            border.color: "grey"
                            anchors {
                                horizontalCenter: parent.horizontalCenter
                                bottom: parent.bottom
                            }
                            Text {
                                id: txt_on
                                visible: mainVM.colorConfigVM.darkTheme
                                text: qsTr("On")
                                font.pixelSize: 22
                                horizontalAlignment: Text.AlignHCenter
                                verticalAlignment: Text.AlignVCenter
                                font.family: "Roboto Medium"
                                font.italic: true
                                color: mainVM.colorConfigVM.color4
                                anchors {
                                    top: parent.top
                                    bottom: parent.bottom
                                    right: parent.right
                                    rightMargin: 35
                                    left: parent.left
                                }

                            }
                            Text {
                                id: txt_off
                                visible: !mainVM.colorConfigVM.darkTheme
                                text: qsTr("Off")
                                font.pixelSize: 22
                                horizontalAlignment: Text.AlignHCenter
                                verticalAlignment: Text.AlignVCenter
                                font.family: "Roboto Medium"
                                font.italic: true
                                color: mainVM.colorConfigVM.color4
                                anchors {
                                    top: parent.top
                                    bottom: parent.bottom
                                    right: parent.right
                                    leftMargin: 20
                                    left: parent.left
                                }
                            }

                            Rectangle {
                                id: rect_circle
                                width: 41
                                height: 41
                                x: mainVM.colorConfigVM.posCircleButton
                                radius: height/2
                                color: mainVM.colorConfigVM.colorAux2
                                anchors {
                                    verticalCenter: parent.verticalCenter
                                }
                            }
                            Switch {
                                id: switch_Dark
                                enabled: true
                                anchors.fill: parent
                                checked: mainVM.switchThemeChecked
                                opacity: 0
                                onClicked: {
                                    console.log("Switch dark is now " + (checked ? "on" : "off"));
                                    if (checked) {
                                        anim_Switchb.running = true
                                        anim_Cor.to = "#EBEBED"
                                        rect_cobertura.color = "#2b2b2b"
                                    }
                                    else {
                                        anim_Switch.running = true
                                        anim_Cor.to = "#111113"
                                        rect_cobertura.color = "#C8C5C9"
                                    }
                                    anim_Cor.running = true
                                    coberanim.running = true
                                    telaconfig.darkmode()
                                    switch_Dark.enabled = false
                                }
                            }
                            NumberAnimation {
                                id: anim_Switch
                                target: rect_circle
                                easing.type: Easing.Linear
                                properties: "x"
                                to: 2
                                duration: 700
                            }
                            NumberAnimation {
                                id: anim_Switchb
                                target: rect_circle
                                easing.type: Easing.Linear
                                properties: "x"
                                to: 62
                                duration: 700
                            }
                            ColorAnimation {
                                id: anim_Cor
                                properties: "color"
                                target: rect_circle
                                easing.type: Easing.InQuart
                                duration: 700
                            }
                        }
                        Button
                        {
                            id:btn_dark
                            display: AbstractButton.IconOnly
                            icon.source: "qrc:/Icones/moon.svg"
                            icon.color: mainVM.colorConfigVM.color4
                            icon.height: 32*2.2
                            icon.width: 30*2.2
                            //anchors.centerIn: parent
                            anchors.top: parent.top
                            anchors.horizontalCenter: parent.horizontalCenter
                            enabled: false

                            hoverEnabled: false
                            background: Rectangle{
                                color: "transparent"
                                anchors.fill: btn_dark
                            }

                            onClicked: {
//                                telaconfig.wifiClicked()
                            }
                            onPressed: {
//                                btn_wifi.opacity = 0.6
                            }
                            onReleased: {
//                                btn_wifi.opacity = 1
                            }
                        }
                    }
                }
//------------------------------------------------------------------------------------- Retângulo superior central
                Rectangle {
                    id: rect_GridCenter
                    color: mainVM.colorConfigVM.color1
                    radius: 16
                    Layout.fillHeight: true
                    Layout.fillWidth: true
                    Layout.rowSpan: 1
                    border.width: 2
                    border.color: mainVM.colorConfigVM.color5

                    Rectangle {
                        id: rec_qr
                        width: 250
                        height: 27
                        border.width: 2
                        border.color: mainVM.colorConfigVM.colorAux3
                        radius:16
                        color: "white"
                        anchors {
                            horizontalCenter: parent.horizontalCenter
                            bottom: rec_ok.top
                            bottomMargin: 8
                        }

                        TextInput {
                            id: txt_qr
                            enabled: mainVM.identifierTextInputEnabled
                            text: mainVM.identifierValue
                            font.pixelSize : 22
                            horizontalAlignment: Text.AlignHCenter
                            verticalAlignment: Text.AlignVCenter
                            font.styleName: "Normal"
                            font.family: "Roboto"
                            color: "black"
                            inputMethodHints: Qt.ImhHiddenText
                            echoMode: TextInput.Normal//EchoOnEdit
                            selectByMouse: true
                            maximumLength: 20
                            anchors{
                                fill: parent
                                leftMargin: 16
                                rightMargin: 16
                            }
                            inputMask: "D"  //"D" means allow digits only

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
                        height: 60
                        border.width: 2
                        border.color: mainVM.colorConfigVM.colorAux3
                        radius:16
                        color: mainVM.colorConfigVM.color3
                        anchors {
                            left: rec_qr.left
                            right: rec_qr.right
                            bottom: rec_qr.top
                            bottomMargin: 10
                        }

                        Text {
                            id: txt_instru
                            font.pixelSize : 17
                            horizontalAlignment: Text.AlignHCenter
                            verticalAlignment: Text.AlignVCenter
                            font.styleName: "Normal"
                            font.family: "Roboto medium"
                            color: mainVM.colorConfigVM.color4
                            text: qsTr("Número Identificador do Testador")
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
                        width: 130
                        height: 35
                        border.width: 2
                        border.color: mainVM.colorConfigVM.colorAux3
                        radius:16
                        color: mainVM.colorConfigVM.color3
                        anchors {
                            horizontalCenter: rec_qr.horizontalCenter
                            bottom: parent.bottom
                            bottomMargin: 14
                        }
                        visible: mainVM.identifierOkButtomEnabled
                        Button
                        {
                            id:btn_ok
                            display: AbstractButton.TextBesideIcon
                            icon.source: "qrc:/Icones/check1.svg"
                            icon.color: mainVM.colorConfigVM.color4
                            icon.height: 19
                            icon.width: 18
                            text: "              "
                            hoverEnabled: false
                            background: Rectangle {
                                color: "transparent"
                                anchors.fill: btn_ok
                            }
                            anchors.fill: rec_ok

                            onClicked: {
                                mainVM.identifierValue = txt_qr.text
                                mainVM.identifierOkButtomClicked()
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
                                font.pixelSize: 18
                                font.styleName: "Normal"
                                font.family: "Roboto Medium"
                            }

                        }
                    }

                    Rectangle {
                        id: rec_edit
                        width: 130
                        height: 35
                        border.width: 2
                        border.color: mainVM.colorConfigVM.colorAux3
                        radius:16
                        color: mainVM.colorConfigVM.color3
                        anchors {
                            horizontalCenter: rec_qr.horizontalCenter
                            bottom: parent.bottom
                            bottomMargin: 14
                        }
                        visible: mainVM.identifierEditButtomEnabled
                        Button
                        {
                            id:btn_edit
                            display: AbstractButton.TextBesideIcon
                            icon.source: "qrc:/Icones/pen.svg"
                            icon.color: mainVM.colorConfigVM.color4
                            icon.height: 18
                            icon.width: 18
                            text: "                          "
                            hoverEnabled: false
                            background: Rectangle {
                                color: "transparent"
                                anchors.fill: btn_edit
                            }
                            anchors.fill: rec_edit

                            onClicked: {
                                mainVM.identifierEditButtomClicked()
                            }

                            Text {
                                id: txt_edit
                                anchors{
                                    left: parent.left
                                    leftMargin: 50
                                    top: parent.top
                                    bottom: parent.bottom
                                    right: parent.right
                                }
                                text: qsTr("Editar")
                                horizontalAlignment: Text.AlignLeft
                                verticalAlignment: Text.AlignVCenter
                                color: mainVM.colorConfigVM.color4
                                font.pixelSize: 18
                                font.styleName: "Normal"
                                font.family: "Roboto Medium"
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
                            bottom: rect_GridCenter.bottom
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
                }
//------------------------------------------------------------------------------------- Retangulo superior direito
                Rectangle {
                    id: rect_GridR1
                    color: mainVM.colorConfigVM.color1
                    radius: 16
                    Layout.fillHeight: true
                    Layout.fillWidth: true
                    border.width: 2 ;
                    border.color: mainVM.colorConfigVM.color5

                    Rectangle{
                        id: back_wifi
                        anchors.centerIn: parent
                        width: height
                        height:135
                        color: "transparent"

                        Rectangle {
                            id: rec_switchspace2
                            width: 105
                            height: 45
                            radius: width/2
                            color: mainVM.colorConfigVM.colorAux1
                            border.width: 2
                            border.color: "grey"
                            anchors {
                                horizontalCenter: parent.horizontalCenter
                                bottom: parent.bottom
                            }
                            Text {
                                id: txt_on2
                                //visible: if (mainVM.wifiState === true ) {true} else {false}
                                opacity: if (mainVM.wifiState === true ) {1} else {0}
                                text: qsTr("On")
                                font.pixelSize: 22
                                horizontalAlignment: Text.AlignHCenter
                                verticalAlignment: Text.AlignVCenter
                                font.family: "Roboto Medium"
                                font.italic: true
                                color: mainVM.colorConfigVM.color4
                                anchors {
                                    top: parent.top
                                    bottom: parent.bottom
                                    right: parent.right
                                    rightMargin: 35
                                    left: parent.left
                                }
                                Behavior on opacity {
                                    NumberAnimation {
                                        easing.type: Easing.Linear
                                        duration: 350
                                    }
                                }

                            }
                            Text {
                                id: txt_off2
                                //visible: if (mainVM.wifiState === true) {false} else {true}
                                opacity: if (mainVM.wifiState === true ) {0} else {1}
                                text: qsTr("Off")
                                font.pixelSize: 22
                                horizontalAlignment: Text.AlignHCenter
                                verticalAlignment: Text.AlignVCenter
                                font.family: "Roboto Medium"
                                font.italic: true
                                color: mainVM.colorConfigVM.color4
                                anchors {
                                    top: parent.top
                                    bottom: parent.bottom
                                    right: parent.right
                                    leftMargin: 25
                                    left: parent.left
                                }
                                Behavior on opacity {
                                    NumberAnimation {
                                        easing.type: Easing.Linear
                                        duration: 350
                                    }
                                }
                            }

                            Rectangle {
                                id: rect_circle2
                                width: 41
                                height: 41
                                x: if (mainVM.wifiState === false) {2} else {62}
                                radius: height/2
                                color: mainVM.colorConfigVM.colorAux2
                                anchors {
                                    verticalCenter: parent.verticalCenter
                                }
                            }
                            Switch {
                                id: switch_Wifi
                                enabled: false
                                anchors.fill: parent
                                checked: false
                                opacity: 0
                                onCheckedChanged: {
                                    console.log("Switch 2 is now " + (checked ? "on" : "off")); // estado do Switch não corresponde com a realidade caso saia da tela config e volte
                                    if (checked) {                                           // isto ocorre devido ao "checked: true" do switch_Dark. É possível construir uma variável
                                        switch_Wifi.enabled = false
                                        anim_Switch2.running = true                                 // global para controlar o Switch entre telas, mas foi adaptado para funcionar da mesma forma assim
                                        telaconfig.wifi()
                                    }
                                    else {
                                        switch_Wifi.enabled = false
                                        anim_Switch2.running = true
                                        telaconfig.wifi()
                                    }
                                }
                            }
                            NumberAnimation {
                                id: anim_Switch2
                                target: rect_circle2
                                easing.type: Easing.Linear
                                properties: "x"
                                to: if (mainVM.wifiState === false) {62} else {2}
                                duration: 500
                            }
                        }
                        Button
                        {
                            id:btn_wifi
                            display: AbstractButton.IconOnly
                            icon.source: "qrc:/Icones/wifi.svg"
                            enabled: false
                            icon.color: if (mainVM.wifiState === false) {"#CE1A23"} else {"#22bc2f"}
                            icon.height: 30*2.2
                            icon.width: 36*2.2
                            //anchors.centerIn: parent
                            anchors.top: parent.top
                            anchors.horizontalCenter: parent.horizontalCenter

                            hoverEnabled: false
                            background: Rectangle{
                                color: "transparent"
                                anchors.fill: btn_wifi
                            }

                            onClicked: {
                                telaconfig.wifiClicked()
                            }
                            onPressed: {
                                btn_wifi.opacity = 0.6
                            }
                            onReleased: {
                                btn_wifi.opacity = 1
                            }
                        }
                    }
                }
//------------------------------------------------------------------------------------- Retangulo inferior esquerdo
                Rectangle {
                    id:rect_GridL3
                    color: mainVM.colorConfigVM.color1
                    radius: 16
                    Layout.fillHeight: true
                    Layout.fillWidth: true
                    border.width: 2 ;
                    border.color: mainVM.colorConfigVM.color5

                    Rectangle {
                        id: rec_logout
                        width: height
                        height:135
                        color: "transparent"
                        anchors {
                            centerIn: parent
                        }

                        Button
                        {
                            id:btn_logout
                            display: AbstractButton.IconOnly
                            icon.source: "qrc:/Icones/user.svg"
                            icon.color: mainVM.colorConfigVM.color4
                            icon.height: 70
                            icon.width: 70
                            hoverEnabled: false
                            background: Rectangle{
                                color: "transparent"
                                anchors.fill: btn_logout
                            }
                            anchors.fill: rec_logout

                            onClicked: {
                                mainVM.userLogout()
                            }
                            onPressed: {
                                btn_logout.opacity = 0.6
                                btn_logout2.opacity = 0.6

                            }
                            onReleased: {
                                btn_logout.opacity = 1
                                btn_logout2.opacity = 1

                            }
                        }
                        Button
                        {
                            id:btn_logout2
                            display: AbstractButton.IconOnly
                            icon.source: "qrc:/Icones/logout.svg"
                            icon.color: mainVM.colorConfigVM.color4
                            icon.height: 35
                            icon.width: 35
                            rotation: 180
                            hoverEnabled: false
                            background: Rectangle{
                                color: "transparent"
                                anchors.fill: btn_logout2
                            }
                            anchors {
                                top: btn_logout.top
                                topMargin: 20
                                left: btn_logout.left
                                leftMargin: -2

                            }

                        }
                    }
                }

//------------------------------------------------------------------------------------- Retangulo inferior central
                Rectangle {
                    id: rect_Gr
                    color: mainVM.colorConfigVM.color1
                    radius: 16
                    Layout.fillHeight: true
                    Layout.fillWidth: true
                    border.width: 2 ;
                    border.color: mainVM.colorConfigVM.color5

                    Rectangle{
                        id: back_wif
                        anchors.centerIn: parent
                        width: 170
                        height:150
                        color: "transparent"

//------------------------------------------------------------------------------------- Retangulo inferior central com combo box
                        // ComboBox {
                        //     id: comboLang
                        //     model: [ "Português", "English", "Español" ]
                        //     currentIndex: 0
                        //     width: 170
                        //     height:50
                        //     background: Rectangle{
                        //         color: mainVM.colorConfigVM.color4
                        //         radius: 16
                        //         anchors.fill: comboLang
                        //     }
                        //     font.pixelSize: 25
                        //     anchors {
                        //         horizontalCenter: rec_qr.horizontalCenter
                        //         bottom: parent.bottom
                        //         bottomMargin: 50
                        //     }

                        //     onCurrentIndexChanged: {
                        //         var t = translatorItem || translator;
                        //         if (!t) {
                        //             console.warn("qml: nenhum translator exposto no contexto (translatorItem/translator)");
                        //             return;
                        //         }
                        //         var enumValue = 1; // Português por padrão

                        //         if (currentIndex === 0)
                        //             enumValue = 1; // Portuguese
                        //         else if (currentIndex === 1){
                        //             enumValue = 2; // English
                        //         }
                        //         else if (currentIndex === 2)
                        //             enumValue = 3; // Spanish

                        //         if (typeof t.selectLanguageByEnum === "function") {
                        //             t.selectLanguageByEnum(enumValue);
                        //             console.log("qml: selectLanguageByEnum chamado com", enumValue);
                        //         } else if (typeof t.setLanguage === "function") {
                        //             t.setLanguage(enumValue);
                        //             console.log("qml: setLanguage chamado com", enumValue);
                        //         } else {
                        //             console.warn("qml: translator não tem função de mudança de idioma");
                        //         }
                        //     }
                        // }

//------------------------------------------------------------------------------------- Retangulo inferior central com bandeiras
                        Rectangle{
                            id: back0_blue
                            anchors.centerIn: parent
                            width: 280
                            height: 135
                            color: "transparent"

                            // estado local: qual botão/idioma está selecionado (0..2)
                            property int selectedLangIndex: mainVM.currentLanguageIndex

                            Component.onCompleted: {
                                back0_blue.selectedLangIndex = mainVM.currentLanguageIndex
                            }



                            Row {
                                id: rowBlue
                                anchors.fill: parent
                                anchors.margins: 8
                                spacing: 8
                                anchors.verticalCenter: parent.verticalCenter

                                Repeater {
                                    id: repLang
                                    model: 3

                                    delegate: Column {
                                        width: back0_blue.width / 3 - 10
                                        spacing: 6
                                        anchors.verticalCenter: parent.verticalCenter

                                        property int thisIndex: index
                                        property int enumForThis: (thisIndex === 0 ? 1 : (thisIndex === 1 ? 2 : 3))

                                        // cor fixa do ícone (não fica verde ao clicar)
                                        property string iconColorDefault: "white" // altere aqui se quiser outra cor




                                        // Container para centralizar ícone com o botão
                                        Item {
                                            width: 80
                                            height: 40

                                            // Imagem da bandeira (sempre preserva cores)
                                            Image {
                                                id: flagImg
                                                anchors.centerIn: parent
                                                source: thisIndex === 0 ? "qrc:/Icones/flagBrazil.png"
                                                       : thisIndex === 1 ? "qrc:/Icones/flagUSA.png"
                                                       : "qrc:/Icones/flagSpain.png"
                                                fillMode: Image.PreserveAspectFit
                                                width: 70
                                                height: 60
                                                smooth: true
                                            }

                                            // MouseArea para comportamento de clique (chame a mesma função que o Button usava)
                                            MouseArea {
                                                anchors.fill: parent
                                                onClicked: {
                                                    // exemplo: se o Button chamava telaconfig.btClicked(), use o mesmo:
                                                    if (typeof telaconfig !== "undefined" && telaconfig.btClicked) telaconfig.btClicked()
                                                    // ou chame sua lógica de seleção, ex:
                                                    // back0_blue.selectedLangIndex = thisIndex
                                                    // mainVM.currentLanguageIndex = thisIndex
                                                }
                                                hoverEnabled: false
                                            }
                                        }

                                        // ---------------- BOTÃO CHECK BOX ----------------
                                        Item {
                                            width: 80
                                            height: 36

                                            CheckBox {
                                                id: langCheck
                                                anchors.verticalCenter: parent.verticalCenter
                                                anchors.horizontalCenter: parent.horizontalCenter
                                                anchors.horizontalCenterOffset: 9

                                                checked: back0_blue.selectedLangIndex === thisIndex
                                                text: ""   // <<< SEM TEXTO

                                                indicator: Rectangle {
                                                    width: 30
                                                    height: 30
                                                    radius: 6
                                                    border.width: 2
                                                    border.color: "grey"
                                                    //border.color: langCheck.checked ? "#22bc2f" : "grey" <<-- se quiser que a borda também fique verde ao clicar
                                                    color: langCheck.checked ? "#22bc2f" : "transparent"

                                                    // --- CHECK (ON) COM SVG
                                                    Image {
                                                        anchors.centerIn: parent
                                                        width: 18
                                                        height: 18
                                                        fillMode: Image.PreserveAspectFit
                                                        visible: langCheck.checked
                                                        source: "qrc:/Icones/check.svg"
                                                    }
                                                }


                                                onClicked: {
                                                    mainVM.currentLanguageIndex = thisIndex
                                                    back0_blue.selectedLangIndex = thisIndex

                                                    var t = translatorItem || translator;
                                                    if (t) {
                                                        var enumValue = enumForThis;
                                                        if (typeof t.selectLanguageByEnum === "function")
                                                            t.selectLanguageByEnum(enumValue);
                                                        else if (typeof t.setLanguage === "function")
                                                            t.setLanguage(enumValue);
                                                    }

                                                    if (typeof comboLang !== "undefined") {
                                                        comboLang.currentIndex = thisIndex;
                                                    }
                                                }
                                            }
                                        }
                                    }
                                } // end Repeater
                            } // end Row
                        }// end bandeiras
                    }
                }

//------------------------------------------------------------------------------------- Retangulo inferior direito
                Rectangle {
                    id:rect_GridR3
                    color: mainVM.colorConfigVM.color1
                    radius: 16
                    Layout.fillHeight: true
                    Layout.fillWidth: true
                    border.width: 2 ;
                    border.color: mainVM.colorConfigVM.color5

                    Rectangle{
                        id: back_blue
                        anchors.centerIn: parent
                        width: height
                        height:135
                        color: "transparent"

                        Rectangle {
                            id: rec_switchspace3
                            width: 105
                            height: 45
                            radius: width/2
                            color: mainVM.colorConfigVM.colorAux1
                            border.width: 2
                            border.color: "grey"
                            anchors {
                                horizontalCenter: parent.horizontalCenter
                                bottom: parent.bottom
                            }
                            Text {
                                id: txt_on3
                                //visible: if (mainVM.wifiState === true ) {true} else {false}
                                opacity: if (mainVM.bluetooth === true ) {1} else {0}
                                text: qsTr("On")
                                font.pixelSize: 22
                                horizontalAlignment: Text.AlignHCenter
                                verticalAlignment: Text.AlignVCenter
                                font.family: "Roboto Medium"
                                font.italic: true
                                color: mainVM.colorConfigVM.color4
                                anchors {
                                    top: parent.top
                                    bottom: parent.bottom
                                    right: parent.right
                                    rightMargin: 35
                                    left: parent.left
                                }
                                Behavior on opacity {
                                    NumberAnimation {
                                        easing.type: Easing.Linear
                                        duration: 350
                                    }
                                }

                            }
                            Text {
                                id: txt_off3
                                //visible: if (mainVM.wifiState === true) {false} else {true}
                                opacity: if (mainVM.bluetooth === true ) {0} else {1}
                                text: qsTr("Off")
                                font.pixelSize: 22
                                horizontalAlignment: Text.AlignHCenter
                                verticalAlignment: Text.AlignVCenter
                                font.family: "Roboto Medium"
                                font.italic: true
                                color: mainVM.colorConfigVM.color4
                                anchors {
                                    top: parent.top
                                    bottom: parent.bottom
                                    right: parent.right
                                    leftMargin: 25
                                    left: parent.left
                                }
                                Behavior on opacity {
                                    NumberAnimation {
                                        easing.type: Easing.Linear
                                        duration: 350
                                    }
                                }
                            }

                            Rectangle {
                                id: rect_circle3
                                width: 41
                                height: 41
                                x: if (mainVM.bluetooth === false) {2} else {62}
                                radius: height/2
                                color: mainVM.colorConfigVM.colorAux2
                                anchors {
                                    verticalCenter: parent.verticalCenter
                                }
                            }
                            Switch {
                                id: switch_Blue
                                enabled: false
                                anchors.fill: parent
                                checked: false
                                opacity: 0
                                onCheckedChanged: {
                                    console.log("Switch 3 is now " + (checked ? "on" : "off")); // estado do Switch não corresponde com a realidade caso saia da tela config e volte
                                    if (checked) {                                           // isto ocorre devido ao "checked: true" do switch_Dark. É possível construir uma variável
                                        switch_Blue.enabled = false
                                        anim_Switch3.running = true                                 // global para controlar o Switch entre telas, mas foi adaptado para funcionar da mesma forma assim
                                        telaconfig.blue()
                                    }
                                    else {
                                        switch_Blue.enabled = false
                                        anim_Switch3.running = true
                                        telaconfig.blue()
                                    }
                                }
                            }
                            NumberAnimation {
                                id: anim_Switch3
                                target: rect_circle3
                                easing.type: Easing.Linear
                                properties: "x"
                                to: if (mainVM.bluetooth === false) {62} else {2}
                                duration: 500
                            }
                        }
                        Button
                        {
                            id:btn_blue
                            display: AbstractButton.IconOnly
                            icon.source: "qrc:/Icones/blue.svg"
                            enabled: false
                            icon.color: if (mainVM.bluetooth === false) {"#CE1A23"} else {"#22bc2f"}
                            icon.height: 30*2.2
                            icon.width: 26*2.2
                            //anchors.centerIn: parent
                            anchors.top: parent.top
                            anchors.horizontalCenter: parent.horizontalCenter
                            hoverEnabled: false
                            background: Rectangle{
                                color: "transparent"
                                anchors.fill: btn_blue
                            }

                            onClicked: {
                                telaconfig.btClicked()
                            }
                            onPressed: {
                                btn_blue.opacity = 0.6
                            }
                            onReleased: {
                                btn_blue.opacity = 1
                            }
                        }
                    }
                }
            }
        }
    }
}
