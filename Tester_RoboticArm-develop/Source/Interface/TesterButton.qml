import QtQuick 2.7
import QtQuick.Controls 2.0
import QtQuick.Layouts 1.3
import QtQuick.Shapes 1.1

Button {
    id: testerButton

    property alias testerButtonBackgroudColor: background.color
    property alias testerButtonText: testerButton.text
    property alias testerButtonTextColor: testerButton.palette.buttonText
    property alias testerButtonIcon: testerButton.icon.source
    property alias testerButtonIconColor: testerButton.icon.color
    property alias testerButtonIconHeight: testerButton.icon.height
    property alias testerButtonIconWidth: testerButton.icon.width

    signal testerButtonClicked()

    display: AbstractButton.TextBesideIcon
    width: 250
    height: 50
    icon {
        source: "qrc:/Icones/tool.svg"
        color: mainVM.colorConfigVM.color4
        height: 30
        width: 35
    }
    text: qsTr("   Button")
    font {
        pixelSize: 25
        styleName: "Normal"
        family: "Roboto Medium"
    }
    palette {
        buttonText: mainVM.colorConfigVM.color4
    }
    background: Rectangle {
        id: background
        color: mainVM.colorConfigVM.color3
        radius: 16
        border.width: 2
        border.color: mainVM.colorConfigVM.color5
    }
    hoverEnabled: false
    onClicked : {
        testerButtonClicked()
    }
    onPressed : {
        opacity = 0.6
    }
    onReleased : {
       opacity = 1
    }
}
