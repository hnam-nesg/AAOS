import QtQuick
import QtQuick.Controls
import Nesg.Settings 1.0

Item {
    id: root
    anchors.fill: parent

    readonly property var wifi: SettingsBackend.wifi
    property string pendingSsid: ""
    property string pendingSecurity: ""
    property bool pendingKnown: false

    function signalText(level) {
        if (level >= -55)
            return "Rất mạnh"
        if (level >= -67)
            return "Mạnh"
        if (level >= -75)
            return "Trung bình"
        return "Yếu"
    }

    function bandText(frequency) {
        if (frequency >= 5925)
            return "6 GHz"
        if (frequency >= 4900)
            return "5 GHz"
        if (frequency > 0)
            return "2.4 GHz"
        return ""
    }

    function requestConnection(ssid, security, secured, known) {
        if (!ssid || ssid.length === 0)
            return

        if (known || !secured) {
            wifi.connectNetwork(ssid, "", security)
            return
        }

        root.pendingSsid = ssid
        root.pendingSecurity = security
        root.pendingKnown = known
        passwordField.text = ""
        wifiStatusMessage.text = ""
        passwordVisible.checked = false
        passwordPanel.visible = true
        passwordField.forceActiveFocus()
    }

    Component.onCompleted: {
        wifi.refresh()
        if (wifi.enabled)
            scanDelay.restart()
    }

    Timer {
        id: scanDelay
        interval: 500
        repeat: false
        onTriggered: {
            if (wifi.enabled && wifi.ready)
                wifi.scan()
        }
    }

    Connections {
        target: wifi

        function onEnabledChanged() {
            if (wifi.enabled)
                scanDelay.restart()
            else
                passwordPanel.visible = false
        }

        function onErrorOccurred(message) {
            console.log("[Wifi.qml] Wi-Fi error:", message)
        }
    }

    Row {
        width: parent.width
        height: 100

        ButtonControl {
            width: parent.width / 2
            height: 100
            activeText: true
            contentText: "Mạng Wi‑Fi"
            fontSize: 25
        }

        ButtonControl {
            width: parent.width / 2
            height: 100
            activeText: true
            contentText: "Thông tin kết nối"
            fontSize: 25
        }
    }

    Image {
        anchors.horizontalCenter: parent.horizontalCenter
        y: 100
        width: 660
        height: 2
        source: "images/line_devider.png"
    }

    Text {
        x: 30
        y: 118
        width: 560
        height: 44
        font.family: fontLoader.name
        font.pixelSize: 20
        color: "white"
        text: wifi.enabled
              ? (wifi.connectedSsid.length > 0
                 ? "Đã kết nối với " + wifi.connectedSsid
                 : "Chọn một mạng khả dụng bên dưới để kết nối")
              : "Wi‑Fi đang tắt"
        verticalAlignment: Text.AlignVCenter
    }

    SwitchButton {
        id: wifiSwitch
        x_: 630
        y: 120
        check: wifi.enabled

        onCheckChanged: {
            if (wifi.enabled !== check)
                wifi.enabled = check
        }
    }

    Flickable {
        id: networkArea
        x: 30
        y: 170
        width: 800
        height: 385
        clip: true
        contentWidth: width
        contentHeight: networkColumn.height + 20
        flickableDirection: Flickable.VerticalFlick

        Column {
            id: networkColumn
            width: parent.width
            spacing: 14
            visible: wifi.enabled

            Rectangle {
                width: 680
                height: wifi.connectedSsid.length > 0 ? 112 : 64
                radius: 10
                color: "#3f6f6f6f"

                Text {
                    x: 20
                    y: 10
                    width: 440
                    height: 32
                    font.family: fontLoader.name
                    font.pixelSize: 20
                    color: "white"
                    text: wifi.connectedSsid.length > 0
                          ? wifi.connectedSsid
                          : "Chưa kết nối mạng Wi‑Fi"
                    verticalAlignment: Text.AlignVCenter
                }

                Text {
                    x: 20
                    y: 46
                    width: 500
                    height: 42
                    visible: wifi.connectedSsid.length > 0
                    font.family: fontLoader.name
                    font.pixelSize: 15
                    color: "#c8d2df"
                    text: "IP " + (wifi.ipAddress.length > 0 ? wifi.ipAddress : "đang cấp...")
                          + "   •   " + root.bandText(wifi.frequency)
                          + "   •   " + wifi.linkSpeed + " Mbps"
                    verticalAlignment: Text.AlignVCenter
                }

                ButtonControl {
                    anchors.right: parent.right
                    anchors.rightMargin: 18
                    anchors.verticalCenter: parent.verticalCenter
                    width: 105
                    height: 42
                    activeText: true
                    contentText: wifi.connectedSsid.length > 0 ? "Ngắt" : "Quét mạng"
                    fontSize: 17

                    onClicked: {
                        if (wifi.connectedSsid.length > 0)
                            wifi.disconnectNetwork()
                        else
                            wifi.scan()
                    }
                }
            }

            Row {
                width: 680
                height: 42

                Text {
                    width: 440
                    height: parent.height
                    font.family: fontLoader.name
                    font.pixelSize: 20
                    color: "white"
                    text: wifi.scanning ? "Mạng khả dụng - đang quét..." : "Mạng khả dụng"
                    verticalAlignment: Text.AlignVCenter
                }

                ButtonControl {
                    width: 240
                    height: parent.height
                    activeText: true
                    contentText: wifi.scanning ? "Đang quét..." : "Quét lại"
                    fontSize: 18
                    enabled: !wifi.scanning
                    opacity: enabled ? 1.0 : 0.55
                    onClicked: wifi.scan()
                }
            }

            ListView {
                id: wifiList
                width: parent.width
                height: Math.max(1, count) * 92
                model: SettingsBackend.wifiNetworkModel
                spacing: 10
                interactive: false
                clip: true

                delegate: Rectangle {
                    width: 680
                    height: 82
                    radius: 10
                    color: model.connected ? "#55325c83" : "#3f6f6f6f"
                    border.width: model.connected ? 1 : 0
                    border.color: "#8cc8ff"

                    Image {
                        x: 18
                        anchors.verticalCenter: parent.verticalCenter
                        width: 34
                        height: 34
                        source: "images/wifi.png"
                        opacity: model.level >= -75 ? 1.0 : 0.55
                    }

                    Text {
                        x: 68
                        y: 10
                        width: 315
                        height: 30
                        font.family: fontLoader.name
                        font.pixelSize: 21
                        color: "white"
                        text: model.ssid
                        elide: Text.ElideRight
                        verticalAlignment: Text.AlignVCenter
                    }

                    Text {
                        x: 68
                        y: 43
                        width: 380
                        height: 24
                        font.family: fontLoader.name
                        font.pixelSize: 14
                        color: "#c8d2df"
                        text: model.security + "   •   "
                              + root.signalText(model.level) + "   •   "
                              + root.bandText(model.frequency)
                        verticalAlignment: Text.AlignVCenter
                    }

                    ButtonControl {
                        anchors.right: parent.right
                        anchors.rightMargin: model.known && !model.connected ? 95 : 18
                        anchors.verticalCenter: parent.verticalCenter
                        width: 112
                        height: 42
                        activeText: true
                        contentText: model.connected ? "Đã nối"
                                     : model.known ? "Kết nối"
                                     : model.secured ? "Mật khẩu"
                                     : "Kết nối"
                        fontSize: 16
                        enabled: !model.connected
                        opacity: enabled ? 1.0 : 0.65

                        onClicked: root.requestConnection(
                                       model.ssid,
                                       model.security,
                                       model.secured,
                                       model.known)
                    }

                    ButtonControl {
                        anchors.right: parent.right
                        anchors.rightMargin: 10
                        anchors.verticalCenter: parent.verticalCenter
                        width: 78
                        height: 38
                        visible: model.known && !model.connected
                        activeText: true
                        contentText: "Quên"
                        fontSize: 15
                        onClicked: wifi.forgetNetwork(model.ssid)
                    }
                }
            }
        }
    }

    Text {
        x: 30
        y: 548
        width: 780
        height: 28
        font.family: fontLoader.name
        font.pixelSize: 14
        color: wifi.statusMessage.length > 0 ? "#f7c977" : "#9fb0c5"
        text: wifi.statusMessage
        elide: Text.ElideRight
        verticalAlignment: Text.AlignVCenter
    }

    Rectangle {
        id: passwordPanel
        anchors.centerIn: parent
        width: 700
        height: 520
        radius: 14
        color: "#f0161d28"
        border.width: 1
        border.color: "#708ca7c7"
        z: 100
        visible: false
        property bool uppercase: false
        property var numberRow: ["1", "2", "3", "4", "5", "6", "7", "8", "9", "0"]
        property var topRow: ["q", "w", "e", "r", "t", "y", "u", "i", "o", "p"]
        property var middleRow: ["a", "s", "d", "f", "g", "h", "j", "k", "l"]
        property var bottomRow: ["z", "x", "c", "v", "b", "n", "m"]
        property var symbolRow: ["@", ".", "-", "_", "!", "#", "$", "%", "&", "*"]

        function insertCharacter(character) {
            var value = uppercase ? character.toUpperCase() : character
            passwordField.insert(passwordField.cursorPosition, value)
        }

        function removeCharacter() {
            if (passwordField.selectedText.length > 0) {
                passwordField.remove(
                            passwordField.selectionStart,
                            passwordField.selectionEnd)
            } else if (passwordField.cursorPosition > 0) {
                var position = passwordField.cursorPosition
                passwordField.remove(position - 1, position)
            }
        }

        MouseArea {
            anchors.fill: parent
        }

        Text {
            x: 28
            y: 14
            width: 644
            height: 38
            font.family: fontLoader.name
            font.pixelSize: 24
            color: "white"
            text: "Kết nối " + root.pendingSsid
            elide: Text.ElideRight
        }

        Text {
            x: 28
            y: 52
            width: 644
            height: 26
            font.family: fontLoader.name
            font.pixelSize: 15
            color: "#b8c5d5"
            text: "Bảo mật: " + root.pendingSecurity
        }

        TextField {
            id: passwordField
            x: 28
            y: 82
            width: 644
            height: 52
            color: "white"
            font.pixelSize: 19
            placeholderText: "Nhập mật khẩu Wi‑Fi"
            placeholderTextColor: "#8795a8"
            echoMode: passwordVisible.checked ? TextInput.Normal : TextInput.Password
            selectByMouse: true

            background: Rectangle {
                radius: 8
                color: "#60303a47"
                border.width: passwordField.activeFocus ? 2 : 1
                border.color: passwordField.activeFocus ? "#8cc8ff" : "#667386"
            }

            onAccepted: connectButton.clicked()

            TapHandler {
                onTapped: {
                    passwordField.forceActiveFocus()
                }
            }
        }

        CheckBox {
            id: passwordVisible
            x: 28
            y: 136
            width: 190
            height: 40
            text: "Hiện mật khẩu"

            contentItem: Text {
                text: passwordVisible.text
                color: "white"
                font.pixelSize: 15
                verticalAlignment: Text.AlignVCenter
                leftPadding: passwordVisible.indicator.width + 8
            }
        }

        component CharacterKey: ButtonControl {
            required property string character
            width: 56
            height: 40
            activeText: true
            contentText: passwordPanel.uppercase
                         ? character.toUpperCase()
                         : character
            fontSize: 17
            onClicked: passwordPanel.insertCharacter(character)
        }

        Row {
            anchors.horizontalCenter: parent.horizontalCenter
            y: 180
            spacing: 5

            Repeater {
                model: passwordPanel.numberRow
                delegate: CharacterKey {
                    required property string modelData
                    character: modelData
                }
            }
        }

        Row {
            anchors.horizontalCenter: parent.horizontalCenter
            y: 224
            spacing: 5

            Repeater {
                model: passwordPanel.topRow
                delegate: CharacterKey {
                    required property string modelData
                    character: modelData
                }
            }
        }

        Row {
            anchors.horizontalCenter: parent.horizontalCenter
            y: 268
            spacing: 5

            Repeater {
                model: passwordPanel.middleRow
                delegate: CharacterKey {
                    required property string modelData
                    character: modelData
                }
            }
        }

        Row {
            anchors.horizontalCenter: parent.horizontalCenter
            y: 312
            spacing: 5

            ButtonControl {
                width: 76
                height: 40
                activeText: true
                contentText: passwordPanel.uppercase ? "abc" : "ABC"
                fontSize: 16
                onClicked: passwordPanel.uppercase = !passwordPanel.uppercase
            }

            Repeater {
                model: passwordPanel.bottomRow
                delegate: CharacterKey {
                    required property string modelData
                    character: modelData
                }
            }

            ButtonControl {
                width: 76
                height: 40
                activeText: true
                contentText: "⌫"
                fontSize: 20
                onClicked: passwordPanel.removeCharacter()
            }
        }

        Row {
            anchors.horizontalCenter: parent.horizontalCenter
            y: 356
            spacing: 5

            Repeater {
                model: passwordPanel.symbolRow
                delegate: CharacterKey {
                    required property string modelData
                    character: modelData
                }
            }
        }

        Row {
            anchors.horizontalCenter: parent.horizontalCenter
            y: 400
            spacing: 8

            ButtonControl {
                width: 120
                height: 40
                activeText: true
                contentText: "Xóa hết"
                fontSize: 15
                onClicked: passwordField.clear()
            }

            ButtonControl {
                width: 320
                height: 40
                activeText: true
                contentText: "Dấu cách"
                fontSize: 15
                onClicked: passwordPanel.insertCharacter(" ")
            }
        }

        ButtonControl {
            x: 448
            y: 460
            width: 104
            height: 44
            activeText: true
            contentText: "Hủy"
            fontSize: 17
            onClicked: passwordPanel.visible = false
        }

        ButtonControl {
            id: connectButton
            x: 566
            y: 460
            width: 106
            height: 44
            activeText: true
            contentText: "Kết nối"
            fontSize: 17

            onClicked: {
                if (passwordField.text.length < 8
                        && root.pendingSecurity !== "WEP") {
                    wifiStatusMessage.text = "Mật khẩu cần ít nhất 8 ký tự"
                    return
                }

                wifi.connectNetwork(
                            root.pendingSsid,
                            passwordField.text,
                            root.pendingSecurity)
                passwordPanel.visible = false
            }
        }

        Text {
            id: wifiStatusMessage
            x: 28
            y: 454
            width: 400
            height: 44
            color: "#ffbd6b"
            font.pixelSize: 13
            wrapMode: Text.WordWrap
            verticalAlignment: Text.AlignVCenter
        }
    }
}
