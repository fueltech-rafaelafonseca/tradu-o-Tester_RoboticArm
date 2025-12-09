import QtQuick 2.7
import QtQuick.Controls 2.0
import QtQuick.Layouts 1.3
import QtQuick.Shapes 1.1

Popup
{
    id: connectRootId
    width: 500
    height: 180
    focus: true
    modal: true
    x: -width/2
    y: -height/2

    property alias password: passwordInputID.text;
    property var wifi_Item;

    signal cancel()
    signal connect(string password)

//    closePolicy: Popup.NoAutoClose

    //anchors.centerIn: Overlay.overlay
    //: (appWindowId.width / 2) - (connectRootId.width / 2)
    //y: inputPanelID.active ? (inputPanelID.y - connectRootId.height - 10) : (appWindowId.height / 2) - (connectRootId.height / 2)
    //y: (inputPanelID.y / 2) - (connectRootId.height / 2)

    function connectAction()
    {
        connectRootId.connect(passwordInputID.text);
    }

    // backgroud
    background: Rectangle
    {
        id: backgroundId
        implicitWidth: connectRootId.width
        implicitHeight: connectRootId.height
        color: mainVM.colorConfigVM.color2
        border.width: 4
        border.color: mainVM.colorConfigVM.color1
        anchors.fill: parent

//-------------------------------------------------------------------------------------   Chanfros
        Shape {
            id:shapechanfroL
            opacity: 1
            ShapePath {
                strokeWidth: 0.01
                strokeColor: "transparent"
                fillColor: mainVM.colorConfigVM.color1
                capStyle: ShapePath.RoundCap
                PathLine { x: 0; y: 15 }
                PathLine { x: 20; y: 45 }
                PathLine { x: 20; y:  135}
                PathLine { x: 0; y: 165 }
                PathLine { x: 0; y: 15 }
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
                PathLine { x: connectRootId.width; y: 0 }
                PathLine { x: connectRootId.width; y: 15 }
                PathLine { x: connectRootId.width - 20; y: 45 }
                PathLine { x: connectRootId.width - 20; y: connectRootId.height - 45 }
                PathLine { x: connectRootId.width; y: connectRootId.height - 15 }
                PathLine { x: connectRootId.width; y: 0 }
            }
        }
    }

    contentItem: Item
    {
        id: backtelaconect
        anchors{
            horizontalCenter: parent.horizontalCenter
            verticalCenter: parent.verticalCenter
            left: parent.left
            leftMargin: 32
            top: parent.top
            topMargin: 10
        }
//---------------------------------------------------------------------
        Rectangle {
            id: rec_ssiID
            height: 34
            width: ssiID.width+16
            color: mainVM.colorConfigVM.color1
            radius: 8
            anchors{
                left: parent.left
                top: parent.top
            }
            Text
            {
                id: ssiID
                color: mainVM.colorConfigVM.color4
                font.pixelSize: 20
                text: wifi_Item === null ? "" : wifi_Item.SSI;
                anchors {
                    left: parent.left
                    leftMargin: 8
                    verticalCenter: parent.verticalCenter
                }
            }
        }
//---------------------------------------------------------------------
        Rectangle {
            id: rec_passwordID
            width: passwordID.width + 16
            color: mainVM.colorConfigVM.color1
            radius: 8
            anchors{
                left: parent.left
                top: rec_ssiID.bottom
                topMargin: 8
                bottom: rec_input.top
                bottomMargin: 8
            }
            Text
            {
                id: passwordID
                color: mainVM.colorConfigVM.color4
                font.pixelSize: 16
                text: qsTr("Senha:")
                anchors {
                   left: parent.left
                   leftMargin: 8
                   verticalCenter: parent.verticalCenter
                }
            }
        }
//---------------------------------------------------------------------
        Rectangle {
            id: rec_input
            width: parent.width
            height: 38
            border.width: 2
            border.color: mainVM.colorConfigVM.colorAux3
            radius:16
            color: "white"
            anchors {
                verticalCenter: parent.verticalCenter
                left: rec_passwordID.left
                verticalCenterOffset: 12
            }
            TextInput {
                id: passwordInputID
                enabled: true
                focus: true
                font.pixelSize : 16
                horizontalAlignment: Text.AlignLeft
                verticalAlignment: Text.AlignVCenter
                font.styleName: "Normal"
                font.family: "Roboto"
                color: "black"
                inputMethodHints: Qt.ImhHiddenText
                echoMode: TextInput.Password//EchoOnEdit
                passwordCharacter: ""
                selectByMouse: true
                maximumLength: 20
                anchors{
                    fill: parent
                    leftMargin: 16
                    rightMargin: 16
                }
                Keys.onReleased:
                {
                    if (event.key === Qt.Key_Return)
                    {
                        connectRootId.connectAction();
                    }
                }
                Component.onCompleted: {
                   Qt.callLater(function() {
                       passwordInputID.forceActiveFocus()
                   })
               }
            }
        }
//---------------------------------------------------------------------
        Rectangle {
            id: rec_ok
            width: 160
            height: 40
            border.width: 2
            border.color: mainVM.colorConfigVM.colorAux3
            radius:16
            color: "#22bc2f"
            anchors {
                top: rec_input.bottom
                topMargin: 8
                right: parent.horizontalCenter
                rightMargin: 4
            }
            Button
            {
                id:okBtnId
                display: AbstractButton.TextBesideIcon
                icon.source: "qrc:/Icones/checkok.svg"
                icon.color: mainVM.colorConfigVM.color4
                icon.height: 22
                icon.width: 22
                text: "                               "
                hoverEnabled: false
                background: Rectangle{
                    color: "transparent"
                    anchors.fill: okBtnId
                }
                enabled: true
                anchors.fill: rec_ok
                onClicked: {
                    connectRootId.connectAction();
                }
                onPressed: {
                    rec_ok.opacity = 0.6
                }
                onReleased: {
                    rec_ok.opacity = 1
                }
                Text {
                    id: txt_ok
                    anchors {
                        left: parent.left
                        leftMargin: 53
                        top: parent.top
                        bottom: parent.bottom
                        right: parent.right
                    }
                    text: qsTr("Conectar")
                    horizontalAlignment: Text.AlignLeft
                    verticalAlignment: Text.AlignVCenter
                    color: mainVM.colorConfigVM.color4
                    font.pixelSize: 22
                    font.styleName: "Normal"
                    font.family: "Roboto Medium"
                }
            }
        }
//---------------------------------------------------------------------
        Rectangle {
            id: rec_cancel
            width: 160
            height: 40
            border.width: 2
            border.color: mainVM.colorConfigVM.colorAux3
            radius:16
            color: "#CE1A23" //mainVM.colorConfigVM.color3
            anchors {
                top: rec_input.bottom
                topMargin: 8
                left: rec_ok.right
                leftMargin: 8
            }
            Button
            {
                id:cancelBtnId
                display: AbstractButton.TextBesideIcon
                icon.source: "qrc:/Icones/notcheck.svg"
                icon.color: mainVM.colorConfigVM.color4
                icon.height: 22
                icon.width: 22
                text: "                               "
                hoverEnabled: false
                background: Rectangle{
                    color: "transparent"
                    anchors.fill: cancelBtnId
                }
                enabled: mainVM.productReadVM.buttonOkEnabled
                anchors.fill: rec_cancel
                onClicked: {
                    connectRootId.cancel();
                }
                onPressed: {
                    rec_cancel.opacity = 0.6
                }
                onReleased: {
                    rec_cancel.opacity = 1
                }
                Text {
                    id: txt_cancel
                    anchors{
                        left: parent.left
                        leftMargin: 53
                        top: parent.top
                        bottom: parent.bottom
                        right: parent.right
                    }
                    text: qsTr("Cancelar")
                    horizontalAlignment: Text.AlignLeft
                    verticalAlignment: Text.AlignVCenter
                    color: mainVM.colorConfigVM.color4
                    font.pixelSize: 22
                    font.styleName: "Normal"
                    font.family: "Roboto Medium"
                }
            }
        }
    }
}
