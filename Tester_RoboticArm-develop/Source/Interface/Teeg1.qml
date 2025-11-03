import QtQuick 2.7
import QtQuick.Controls 2.0
import QtQuick.Layouts 1.3
import QtQuick.Shapes 1.1

Item
{
    id: teeg1
    width: 1024
    height: 600

    signal teeg1BackClicked

    property int stop: 0


//CORES
//------------------------------------------------------------------------------------- Esquema de Cores

    property string color1: if (mainVM.darkTheme === true) {"#2b2b2b"} else {"#C8C5C9"} // Detalhes chanfrados
    property string color2: if (mainVM.darkTheme === true) {"#404040"} else {"#D8D3D8"} // Fundo
    property string color3: if (mainVM.darkTheme === true) {"grey"} else {"#EBEBED"} // Botão
    property string color4: if (mainVM.darkTheme === true) {"white"} else {"#2b2b2b"} // Texto
    property string color5: if (mainVM.darkTheme === true) {"#111113"} else {"#C8C5C9"} // Bordas internas


    property string coloraux1: if (mainVM.darkTheme === true) {"#CE1A23"} else {"#22bc2f"} // cor da barra de progresso
    property string coloraux2: if (mainVM.darkTheme === true) {"#EBEBED"} else {"#EBEBED"} // cor da tela de acompanhamento

    // Lista de textos que serão exibidos em múltiplas linhas


    Rectangle{
        id: back
        color: "black"
        x: 8
        y: 74
        width: 1008
        height: 518
        anchors{
            centerIn: parent
            verticalCenterOffset: -height/2 - 8
            horizontalCenterOffset: -width/2 - 8
        }

        MouseArea{
            id: allmouse
            anchors.fill: parent

            onClicked: {
                teeg1.teeg1BackClicked()
            }
        }

        Rectangle{
            height: 350
            color: parent.color
            anchors {
                left: parent.left
                right: parent.right
                bottom: parent.bottom
            }

            ParallelAnimation {
                id: scrollAnimation
               // loops: Animation.Infinite

                PropertyAnimation {
                    target: textItem
                    property: "y"
                    to: -textItem.height
                    duration: 10000
                }
                PropertyAnimation {
                    target: textItem
                    property: "height"
                    to: -0.00001
                    duration: 10000
                }
                PropertyAnimation {
                    target: textItem
                    property: "opacity"
                    to: -0.0001
                    duration: 10000
                }
            }

            TextArea {
                id: textItem
                opacity: 1
                property int i : 0
                text: qsTr("Bom dia!")


                font.pixelSize: 60
                color: "yellow"
                y: 520
                anchors.horizontalCenter: parent.horizontalCenter

            }
            Component.onCompleted: {
                // Iniciar a animação quando o componente for concluído
                scrollAnimation.start()
            }
        }

    }
}
