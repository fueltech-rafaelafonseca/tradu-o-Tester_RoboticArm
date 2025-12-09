import QtQuick 2.7
import QtQuick.Controls 2.0
import QtQuick.Layouts 1.3
import QtQuick.Shapes 1.1


Item {
    id: telaTop
    signal topscrBackClicked
    signal intoconfigClicked
    signal wifiClicked
    signal teeg1Clicked
    signal loginClicked

//  TOP BAR
//------------------------------------------------------------------------------------- Barra superior

    Rectangle   {
        id: topbar
        height: parent.height
        opacity: 1
        color: mainVM.colorConfigVM.color2
        radius: 5
        border.width: 2
        border.color: mainVM.colorConfigVM.color1
        anchors{
            top: parent.top
            left: parent.left
            leftMargin: 8
            topMargin: 8
            right: parent.right
            rightMargin: 8

        }
        Component.onCompleted: {
            console.log("translatorItem at startup:", typeof translatorItem, translatorItem)
        }


        Shape {
            id: shapeR
            opacity: 1
            ShapePath {
                strokeWidth: 0.01
                strokeColor: "transparent"
                fillColor: mainVM.colorConfigVM.color1
                capStyle: ShapePath.RoundCap
                PathLine { x: topbar.width - 283; y: 1 }
                PathLine { x: topbar.width - 349; y: 57 }
                PathLine { x: topbar.width - 283; y: 57 }
                PathLine { x: topbar.width - 283; y: 1 }
            }

        }
        Shape {
            id:shapeL
            opacity: 1
            ShapePath {
                strokeWidth: 0.01
                strokeColor: "transparent"
                fillColor: mainVM.colorConfigVM.color1
                capStyle: ShapePath.RoundCap
                PathLine { x: 283; y: 1 }
                PathLine { x: 349; y: 57 }
                PathLine { x: 283; y: 57 }
                PathLine { x: 283; y: 1 }
            }
        }

//-------------------------------------------------------------------------- LADO DIREITO
        Rectangle {
            id: rec_TopButtonsR
            opacity: 1
            width:285
            color: mainVM.colorConfigVM.color1
            radius: 5
            anchors{
                right: topbar.right
                verticalCenter: topbar.verticalCenter
                bottom: topbar.bottom
            }

//----------------------------------------------------------  Wifi
            Button
            {
                id:btn_wifi
                display: AbstractButton.IconOnly
                visible: false
//                enabled: if (mainVM.topButtons === true) { mainVM.wifiButtonEnable } else {false}
                //enabled: mainVM.topButtons
                enabled: false
                icon.source: "qrc:/Icones/wifi.svg"
                icon.color: if (mainVM.wifiState === false) {"grey"} else {mainVM.colorConfigVM.color4}
                icon.height: 30
                icon.width: 36
                anchors {
                    verticalCenter: rec_TopButtonsR.verticalCenter
                    horizontalCenter: rec_TopButtonsR.horizontalCenter
                    horizontalCenterOffset: -45
                }

                hoverEnabled: false
                background: Rectangle{
                    color: "transparent"
                    anchors.fill: btn_wifi
                }
                onClicked: {
                   telaTop.wifiClicked()
                }
                onPressed: {
                    btn_wifi.opacity = 0.6
                }
                onReleased: {
                    btn_wifi.opacity = 1
                }

            }

//----------------------------------------------------------  Bluetooth
            Button
            {
                id:btn_blue
                display: AbstractButton.IconOnly
                visible: false
                icon.source: "qrc:/Icones/blue.svg"
                icon.color: if (mainVM.bluetooth === false) {"grey"} else {mainVM.colorConfigVM.color4}
                icon.height: 30
                icon.width: 26
                anchors {
                    verticalCenter: rec_TopButtonsR.verticalCenter
                    horizontalCenter: rec_TopButtonsR.horizontalCenter
                    horizontalCenterOffset: 45
                }
                //enabled: mainVM.topButtons
                enabled: false
                hoverEnabled: false
                background: Rectangle{
                    color: "transparent"
                    anchors.fill: btn_blue
                }
            }
        }
//----------------------------------------------------------  API
        Rectangle
        {
            id: rec_api
            visible: true
            height: 64
            width: 200
            radius:16
            color: "transparent"
            anchors
            {
                verticalCenter: rec_TopButtonsR.verticalCenter
                horizontalCenter: rec_TopButtonsR.horizontalCenter
                horizontalCenterOffset: 0
            }
            Rectangle
            {
                id: circ_api
                height: 20
                width: 20
                radius: 10
                border.width: 2
                border.color: "black"
                color: mainVM.colorConfigVM.apiStatusColor
                anchors
                {
                    left: rec_api.left
                    leftMargin: 30
                    verticalCenter: rec_api.verticalCenter
                }
            }
            Text
            {
                id: txt_api
                font.pixelSize : 22
                horizontalAlignment: Text.AlignHCenter
                verticalAlignment: Text.AlignVCenter
                font.styleName: "Normal"
                font.family: "Roboto medium"
                color: mainVM.colorConfigVM.color4
                text: mainVM.apiStatusText
                wrapMode: Text.Wrap
                anchors
                {
                    left: circ_api.right
                    leftMargin: 10
                    verticalCenter: circ_api.verticalCenter
                }
            }
        }
//-------------------------------------------------------------------------- CENTRO
//----------------------------------------------------------   "Testador FT"
        Text {
            id: txt_testadorFT
            text: qsTr("Testador FT")
            font.letterSpacing: 0.5
            font.pixelSize: 42
            horizontalAlignment: Text.AlignHCenter
            verticalAlignment: Text.AlignVCenter
            font.styleName: "Normal"
            font.wordSpacing: 1
            font.family: "Roboto Black"
            font.italic: true
            color: mainVM.colorConfigVM.color4
            anchors{
                horizontalCenter: topbar.horizontalCenter
                verticalCenter: topbar.verticalCenter
            }
            MouseArea{
                id:egg
                width: 22
                anchors {
                    left: parent.left
                    leftMargin: 48
                    bottom: parent.bottom
                    bottomMargin: 9
                    top: parent.top
                    topMargin: 14
                }
                enabled: true

                onPressAndHold: {
                    if(stackViewId.depth === 1) {
                        mainVM.wifiButtonEnable = !mainVM.wifiButtonEnable;
                        mainVM.configButtonVisible = !mainVM.configButtonVisible;
                        //mainVM.partialTestButtonVisible = !mainVM.partialTestButtonVisible;
                    }
                    else{
                        telaTop.teeg1Clicked()
                    }
                }

                Rectangle{
                    anchors.fill: parent
                    color: "transparent"
                    opacity: 0.5
                }
            }
        }

//-------------------------------------------------------------------------- LADO ESQUERDO
        Rectangle {
            id: rec_TopButtonsL
            color: mainVM.colorConfigVM.color1
            width:285
            radius: 5
            anchors {
                left: topbar.left
                bottom: topbar.bottom
                top: topbar.top
            }

//---------------------------------------------------------- Configurações
            Button
            {
                id:btn_config
                visible: if (stackViewId.depth === 1) {mainVM.configButtonVisible} else {false}
                //enabled: mainVM.topButtons
                enabled: mainVM ? mainVM.topButtons : false
                display: AbstractButton.TextBesideIcon
                icon.source: "qrc:/Icones/gear.svg"
                icon.color: mainVM.colorConfigVM.color4
                icon.height: 30
                icon.width: 30
                text: "                                                             "
                hoverEnabled: false
                background: Rectangle{
                    color: "transparent"
                    anchors.fill: btn_config
                }
                anchors.fill: rec_TopButtonsL

                onClicked: {
                    telaTop.intoconfigClicked()
                }
                onPressed: {
                    btn_config.opacity = 0.6

                }
                onReleased: {
                    btn_config.opacity = 1

                }
                Text {
                    id: txt_config
                    color: mainVM.colorConfigVM.color4
                    text: qsTr("Configurações")
                    font.letterSpacing: 0.6
                    horizontalAlignment: Text.AlignLeft
                    verticalAlignment: Text.AlignVCenter
                    font.family: "Roboto Medium"
                    font.pointSize: 20
                    anchors{
                        top: parent.top
                        bottom: parent.bottom
                        left: parent.left
                        leftMargin: 82
                        right: parent.right
                        rightMargin: -40
                    }
                }
            }

//---------------------------------------------------------- Login
            Button
            {
                id:btn_login
                //enabled: mainVM.topButtons
                enabled: mainVM ? mainVM.topButtons : false
                visible: if (stackViewId.depth === 1) {!mainVM.configButtonVisible} else {false}
                display: AbstractButton.TextBesideIcon
                icon.source: "qrc:/Icones/user.svg"
                icon.color: mainVM.colorConfigVM.color4
                icon.height: 28
                icon.width: 28
                text: "                            "
                hoverEnabled: false
                background: Rectangle{
                    color: "transparent"
                    anchors.fill: btn_login
                }
                anchors.fill: rec_TopButtonsL

                onClicked: {
                    telaTop.loginClicked()
                }
                onPressed: {
                    btn_login.opacity = 0.6

                }
                onReleased: {
                    btn_login.opacity = 1

                }
                Text {
                    id: txt_login
                    color: mainVM.colorConfigVM.color4
                    text: qsTr("Login")
                    font.letterSpacing: 0.6
                    horizontalAlignment: Text.AlignLeft
                    verticalAlignment: Text.AlignVCenter
                    font.family: "Roboto Medium"
                    font.pointSize: 20
                    anchors{
                        top: parent.top
                        bottom: parent.bottom
                        left: parent.left
                        leftMargin: 137
                        right: parent.right
                        rightMargin: -40
                    }
                }
            }

//---------------------------------------------------------- Voltar
            Button
            {
                id:btn_voltar
                //enabled: mainVM.topButtons
                enabled: mainVM ? mainVM.topButtons : false
                visible: if (stackViewId.depth > 1) {true} else {false}
                display: AbstractButton.TextBesideIcon
                icon.source: "qrc:/Icones/back.svg"
                icon.color: mainVM.colorConfigVM.color4
                icon.height: 30
                icon.width: 30
                text: "                                                             "
                hoverEnabled: false
                background: Rectangle{
                    color: "transparent"
                    anchors.fill: btn_voltar
                }
                anchors.fill: rec_TopButtonsL

                onClicked: {
                    telaTop.topscrBackClicked()
                }
                onPressed: {
                    btn_voltar.opacity = 0.6
                }
                onReleased: {
                    btn_voltar.opacity = 1
                }
                Text {
                    id: txt_voltar
                    color: mainVM.colorConfigVM.color4
                    text: qsTr("Voltar")
                    font.letterSpacing: 0.6
                    horizontalAlignment: Text.AlignLeft
                    verticalAlignment: Text.AlignVCenter
                    font.family: "Roboto Medium"
                    font.pointSize: 20
                    anchors{
                        top: parent.top
                        bottom: parent.bottom
                        left: parent.left
                        leftMargin: 82
                        right: parent.right
                        rightMargin: -40
                    }
                }

            }



        }
    }
}
