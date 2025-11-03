import QtQuick 2.15
import QtQuick.Controls 2.0
import QtQuick.Shapes 1.1


ApplicationWindow  {
    visible: true
    width: 1024
    height: 600
    color: mainVM.colorConfigVM.colorAux1
    id: begin2


    Item {
        id: begin
        anchors.fill: parent

        TopScreen
        {
            id: topScreen
            Behavior on opacity {
                NumberAnimation {
                    easing.type: Easing.Linear
                    duration: 110
                }
            }
            anchors
            {
                left: parent.left
                top: parent.top
                right: parent.right
            }
            height: 58

            onTopscrBackClicked:
            {
                stackViewId.pop()
            }
            onIntoconfigClicked:
            {
                stackViewId.push(configScr)
            }
            onWifiClicked:
            {
                stackViewId.currentItem.opacity = 0.2
                topScreen.opacity = 0.2
                stackViewId.enabled = false
                mainVM.topButtons = false
                stackViewId2.push(wifiScr, StackView.PushTransition);
            }
            onLoginClicked:
            {
                stackViewId.currentItem.opacity = 0.2
                topScreen.opacity = 0.2
                stackViewId.enabled = false
                mainVM.topButtons = false
                stackViewId2.push(loginScr,StackView.PushTransition);
            }
            onTeeg1Clicked:
            {
                stackViewId.push(teeg1Scr)
            }
        }


// STACKVIEWS
//---------------------------------------------------------------------------------------------------- Stacks 1 e 2
        StackView
        {
            id: stackViewId
            initialItem: homeScr
            anchors.centerIn: begin
            pushEnter: Transition {
                PropertyAnimation {properties: "opacity"; from: 0; to: 1; duration: 200 }
            }

            popExit: Transition {
                PropertyAnimation {properties: "opacity"; from: 1; to: 0; duration: 200 }
            }

            Behavior on opacity {
                NumberAnimation {
                    easing.type: Easing.Linear
                    duration: 200
                }
            }
        }


        StackView
        {
            id:stackViewId2
            anchors.centerIn: begin
            pushEnter: Transition {
                PropertyAnimation {properties: "opacity"; from: 0; to: 1; duration: 200 }
            }

            popExit: Transition {
                PropertyAnimation {properties: "opacity"; from: 1; to: 0; duration: 200 }
            }

            Behavior on opacity {
                NumberAnimation {
                    easing.type: Easing.Linear
                    duration: 200
                }
            }
        }


// TELA INICIAL
//---------------------------------------------------------------------------------------------------- 10 HomeScreen
        Component
        {
            id: homeScr
            HomeScreen
            {
                Connections {
                    target: mainVM

                    function onCallProductScreen() {
                        stackViewId.enabled = false
                        mainVM.topButtons = false
                        stackViewId2.push(productReadScr, StackView.PushTransition); // Push the 'anotherScreen' onto the stack
                    }
                }

                Connections {
                    target: mainVM

                    function onCallSerialScreen() {
                        stackViewId.currentItem.opacity = 0.2
                        topScreen.opacity = 0.2
                        stackViewId.enabled = false
                        mainVM.topButtons = false
                        stackViewId2.push(serialScr, StackView.PushTransition);
                    }
                }

                onMaintenanceClicked:
                {
                    stackViewId.push(manScr);
                }
                onErrorListClicked:
                {
                    stackViewId.push(errorScr);
                }

            }
        }

// TELA DE MANUTENÇÃO
//---------------------------------------------------------------------------------------------------- 20 ManDashboard
        Component
        {
            id: manScr
            PartialTestsScreen
            {
                onErrorListClicked:
                {
                    stackViewId.push(errorScr);
                }
                onReadSerialscrClicked:
                {
                    stackViewId.currentItem.opacity = 0.2
                    topScreen.opacity = 0.2
                    stackViewId.enabled = false
                    mainVM.topButtons = false
                    stackViewId2.push(productReadScr, StackView.PushTransition);

                }
            }
        }

// TELA DE ERROS - botões de funções
//---------------------------------------------------------------------------------------------------- 30 ErrorList
        Component
        {
            id:errorScr
            ErrorList
            {
                onGroupClicked: function(Group)
                {                   
                    var instance = subtstScrCp.createObject(stackViewId, {testResultGroup: Group});
                    stackViewId.push(instance);
                }
            }
        }
// TELA DE ERROS POR TESTE - botões de funções
//---------------------------------------------------------------------------------------------------- 40 SubTestScreen
        Component
        {
            id:subtstScrCp
            SubTestScreen
            {
                onSugestRepairClicked: function(item)
                {
                    stackViewId.currentItem.opacity = 0.2
                    topScreen.opacity = 0.2
                    stackViewId.enabled = false
                    mainVM.topButtons = false
                    var instance = sugestRepairScr.createObject(stackViewId2, {testResultItemError: item});
                    stackViewId2.push(instance, StackView.PushTransition);
                    // stackViewId2.push(sugestRepairScr, StackView.PushTransition);
                }

                onChannelErrorClicked: function(item)
                {
                    stackViewId.currentItem.opacity = 0.2
                    topScreen.opacity = 0.2
                    stackViewId.enabled = false
                    mainVM.topButtons = false
                    var instance = errorDescriptScr.createObject(stackViewId2, {channelDescription: item});
                    stackViewId2.push(instance, StackView.PushTransition);
                    // stackViewId2.push(sugestRepairScr, StackView.PushTransition);
                }

            }
        }
//---------------------------------------------------------------------------------------------------- 50 Config
        Component
        {
            id: configScr
            Config
            {
                Connections {
                    target: mainVM

                    function onLogoutExec() {
                        stackViewId.pop()
                    }
                }
                onWifiClicked:
                {
                    stackViewId.enabled = false
                    mainVM.topButtons = false
                    stackViewId2.push(wifiScr, StackView.PushTransition);
                }
            }

        }
//---------------------------------------------------------------------------------------------------- 60 Teeg1
        Component
        {
            id: teeg1Scr
            Teeg1
            {
                onTeeg1BackClicked:
                {
                    stackViewId.pop()
                }
            }
        }
//---------------------------------------------------------------------------------------------------- 70 Wifi
        Component
        {
            id: wifiScr
            Wifi
            {
                onWifiBackClicked:
                {
                    stackViewId.enabled = true
                    stackViewId.currentItem.opacity = 1
                    topScreen.opacity = 1
                    mainVM.topButtons = true
                    stackViewId2.clear(StackView.PopTransition)
                }
            }
        }


//---------------------------------------------------------------------------------------------------- 70 Login
        Component
        {
            id: loginScr
            Login
            {
                onLoginBackClicked:
                {
                    stackViewId.enabled = true
                    stackViewId.currentItem.opacity = 1
                    topScreen.opacity = 1
                    stackViewId2.clear(StackView.PopTransition)
                    mainVM.topButtons = true
                }
                Connections {
                    target: mainVM

                    function onValidLogin() {
                        stackViewId.enabled = true
                        mainVM.topButtons = true
                        stackViewId.currentItem.opacity = 1
                        topScreen.opacity = 1
                        stackViewId2.clear(StackView.PopTransition)
                    }
                }
            }
        }
//---------------------------------------------------------------------------------------------------- 70 Overwrite Serial Number
        Component
        {
            id: serialScr
            SerialOverwrite
            {
                onSerialBackClicked:
                {
                    stackViewId.enabled = true
                    stackViewId.currentItem.opacity = 1
                    topScreen.opacity = 1
                    stackViewId2.clear(StackView.PopTransition)
                    mainVM.topButtons = true
                }

                // onConfirmButtonClicked:
                // {
                //     stackViewId.enabled = true
                //     stackViewId.currentItem.opacity = 1
                //     topScreen.opacity = 1
                //     stackViewId2.clear(StackView.PopTransition)
                //     mainVM.topButtons = true
                // }

                // onDeclineButtonClicked:
                // {
                //     stackViewId.enabled = true
                //     stackViewId.currentItem.opacity = 1
                //     topScreen.opacity = 1
                //     stackViewId2.clear(StackView.PopTransition)
                //     mainVM.topButtons = true
                // }
            }
        }

//---------------------------------------------------------------------------------------------------- 70 Product Read
        Component
        {
            id: productReadScr
            ProductReadScreen
            {
                onProductReadBackClicked:
                {
                    stackViewId.enabled = true
                    stackViewId.currentItem.opacity = 1
                    topScreen.opacity = 1
                    mainVM.topButtons = true
                    stackViewId2.clear(StackView.PopTransition)
                }
                Connections {
                    target: mainVM

                    function onValidLogin() {
                        stackViewId.enabled = true
                        mainVM.topButtons = true
                        stackViewId2.clear(StackView.PopTransition)
                    }
                }

                Connections {
                    target: mainVM.productReadVM

                    function onCloseWindowSignal() {
                        stackViewId.enabled = true
                        stackViewId.currentItem.opacity = 1
                        topScreen.opacity = 1
                        mainVM.topButtons = true
                        stackViewId2.clear(StackView.PopTransition)
                    }
                }
            }
        }
//---------------------------------------------------------------------------------------------------- 70 SugestRepair
        Component
        {
            id: sugestRepairScr
            SugestRepair
            {
                onSugestRepairBackClicked:
                {
                    stackViewId.enabled = true
                    stackViewId.currentItem.opacity = 1
                    topScreen.opacity = 1
                    stackViewId2.clear(StackView.PopTransition)
                    mainVM.topButtons = true
                }
            }
        }
//---------------------------------------------------------------------------------------------------- 70 Channel Error Description
        Component
        {
            id: errorDescriptScr
            ChannelErrorDescriptionScreen
            {
                onChannelErrDescriptBackClicked:
                {
                    stackViewId.enabled = true
                    stackViewId.currentItem.opacity = 1
                    topScreen.opacity = 1
                    stackViewId2.clear(StackView.PopTransition)
                    mainVM.topButtons = true
                }

                onSugestRepairChannelClicked: function(item)
                {
                    stackViewId.currentItem.opacity = 0.2
                    topScreen.opacity = 0.2
                    stackViewId.enabled = false
                    mainVM.topButtons = false
                    var instance = sugestRepairScr.createObject(stackViewId2, {testResultItemError: item});
                    stackViewId2.push(instance, StackView.PushTransition);
                    // stackViewId2.push(sugestRepairScr, StackView.PushTransition);
                }
            }
        }
    }
}
