import QtQuick
import QtQuick.Layouts
import QtQuick.Controls
import QtQuick.Window 
import QtQuick.Effects
import QtQuick3D
import QtQuick3D.Helpers

Item {
    id: root

	property int level_FL: 0
    property int level_FR: 0
    property int level_RL: 0
	property int level_RR: 0
	property int level_fan: clampFanLevel(hvac.fanSpeed)
    // readonly property string airdistribution: {
    //     var distribution = String(hvac.airDistribution).toUpperCase()
    //     return distribution === "UP"
    //             || distribution === "MIDDLE"
    //             || distribution === "DOWN"
    //             ? distribution
    //             : "MIDDLE"
    // }
    property string airdistribution: ""
    property bool airrecir: true
    property bool airauto: false
    property bool aircondition: false

    readonly property string appFontFamily: typeof AppFontFamily === "string" && AppFontFamily.length > 0 ? AppFontFamily : fontLoader.name
    readonly property string appFontStyleName: typeof AppFontStyleName === "string" && AppFontStyleName.length > 0 ? AppFontStyleName : "Bold Condensed"


    width: 1200
    height: 660

    function formatDisplayValue(value) {
        var v = Number(value)
        if (isNaN(v))
            return "0"
        return String(Math.floor(Math.abs(v)))
    }

    function clampSeatLevel(value) {
        var level = Number(value)
        if (isNaN(level))
            return 0
        return Math.max(-3, Math.min(3, Math.round(level)))
    }

    function clampFanLevel(value) {
        var level = Number(value)
        if (isNaN(level))
            return 0
        return Math.max(0, Math.min(6, Math.round(level)))
    }

    function showPage(pageIndex) {
        var index = Number(pageIndex)
        if (isNaN(index))
            return

        index = Math.max(0, Math.min(swipe.count - 1, Math.round(index)))
        swipe.currentIndex = index
    }

    Background{width: parent.width; height: parent.height; anchors.right: parent.right; anchors.verticalCenter: parent.verticalCenter}

	Rectangle{

		FontLoader{
			id: fontLoader
			source: "images/Roboto-BoldCondensed.ttf"
		}

		y: 55; width: 1196; height: 560; color: "transparent"; radius: 10
		BorderColor{}
		Rectangle {
			anchors.fill: parent
			radius: 10
			color: "transparent"
			border.width: 3
			layer.enabled: true
			layer.effect: MultiEffect {
				blurEnabled: true
				blur:0.6
			}
			BorderColor{borderWidth: 1.5; c1: "white"; c2: "white"}
		}

		SwipeView {
			id: swipe
			anchors.fill: parent
			interactive: true; clip: true
			Page {
				background: null

				Image{
                	anchors.fill: parent
                	source: "images/background.png"
            	}
				SlideBar{id: slide_FL; x: 20; y: 200; onValueChanged: {root.level_FL = value; hvac.seatDriver = value} onDisableSwipeView:{swipe.interactive = true} onEnableSwipeView:{swipe.interactive = false}}

            	SlideBar{id: slide_RL; x: 20; y: 410; onValueChanged: {root.level_RL = value; hvac.seatBehindDriver = value} onDisableSwipeView:{swipe.interactive = true} onEnableSwipeView:{swipe.interactive = false}}

            	SlideBar{id: slide_FR; x: 750; y: 200; onValueChanged: {root.level_FR = value; hvac.seatPassenger = value} onDisableSwipeView:{swipe.interactive = true} onEnableSwipeView:{swipe.interactive = false}}

            	SlideBar{id: slide_RR; x: 750; y: 410; onValueChanged: {root.level_RR = value; hvac.seatBehindPassenger = value} onDisableSwipeView:{swipe.interactive = true} onEnableSwipeView:{swipe.interactive = false}}

				Image{
					x: 533; y: 246; width: 54; height: 89
					source: "images/seat_FL_" + root.level_FL +".png"
				}
				Image{
					x: 609; y: 246; width: 54; height: 89
					source: "images/seat_FR_"+ root.level_FR + ".png"
				}
				Image {
					x: 528; y: 334; width: 60; height: 99
					source: "images/seat_RL_"+ root.level_RL + ".png"
				}

				Image {
					x: 610; y: 334; width: 60; height: 99
					source: "images/seat_RR_"+ root.level_RR + ".png"
				}

				Text{
					x: 30; y: 30; font.family: root.appFontFamily; font.styleName: root.appFontStyleName; font.pixelSize: 30; color: "white"
					text: "Điều chỉnh sưởi ghế"; horizontalAlignment: Text.AlignHCenter; verticalAlignment: Text.AlignVCenter
					MultiEffect {
						anchors.fill: parent; source: parent; shadowEnabled: true
						shadowColor: "black"; shadowOpacity: 1; shadowBlur: 0.5
						shadowHorizontalOffset: 5; shadowVerticalOffset: 5
					}
				}
			}

			Page {
				background: null

				Image{
					width: 1196; height: 555; source: "images/mercedes_air.png"
				}

				Text{
					id: cc; x: 30; y: 30; font.family: root.appFontFamily; font.styleName: root.appFontStyleName; font.pixelSize: 30; color: "white"
					text: "Điều chỉnh điều hòa"; horizontalAlignment: Text.AlignHCenter; verticalAlignment: Text.AlignVCenter
					MultiEffect {
						anchors.fill: parent; source: parent; shadowEnabled: true
						shadowColor: "black"; shadowOpacity: 1; shadowBlur: 0.5
						shadowHorizontalOffset: 5; shadowVerticalOffset: 5
					}
				}

				BluePanel{id: panel; x: 248; y: 420; width: 700; height: 150}

                WindSlideBar {
                    id: fanSlider
                    anchors.centerIn: panel
                    anchors.verticalCenterOffset: 0
                    value: root.level_fan

                    onValueChanged: {
                        var nextLevel = root.clampFanLevel(value)
                        if (root.level_fan !== nextLevel)
                            root.level_fan = nextLevel
                        if (hvac.fanSpeed !== nextLevel)
                            hvac.fanSpeed = nextLevel
                    }

                    onDisableSwipeView: swipe.interactive = false
                    onEnableSwipeView: swipe.interactive = true
                }

                Column{
                    x: 70; y: 120; spacing: 30
                    Rectangle{
                        width: 120; height: 100; color: "#3f6f6f6f"; radius: 15
                        BorderColor{radius: 15}
                        Rectangle {
                            anchors.fill: parent
                            scale: 1.01
                            radius: 15
                            color: "transparent"
                            border.width: 3
                            layer.enabled: true
                            layer.effect: MultiEffect {
                                blurEnabled: true
                                blur:0.6
                            }
                            BorderColor{borderWidth: 2; radius: 15}
                        }
                        HL_Button{id: auto;width: 120; height: 100; radius: 15; visible: root.airauto}
                        ButtonControl {
                            width: 120; height: 100; source: "images/auto.png"; width_image: 50; height_image: 50; text_sub: "Tự động"; text_direct: 40
							onClicked:{hvac.airAuto = checked; if(!root.aircondition){hvac.airCondition = checked; air.checked = checked}}
						}
                    }
                    Rectangle{
                        width: 120; height: 100; color: "#3f6f6f6f"; radius: 15
                        BorderColor{radius: 15}
                        Rectangle {
                            anchors.fill: parent
                            scale: 1.01
                            radius: 15
                            color: "transparent"
                            border.width: 3
                            layer.enabled: true
                            layer.effect: MultiEffect {
                                blurEnabled: true
                                blur:0.6
                            }
                            BorderColor{borderWidth: 2; radius: 15}
                        }
						HL_Button{id: air_condition;width: 120; height: 100; radius: 15; visible: root.aircondition}
                        ButtonControl {
                            id: air; width: 120; height: 100; source: "images/ac.png"; width_image: 50; height_image: 50; text_sub: "Điều hòa"; text_direct: 40
							onClicked:{hvac.airCondition = checked}
						}
                    }
                    Rectangle{
                        width: 120; height: 100; color: "#3f6f6f6f"; radius: 15
                        BorderColor{radius: 15}
                        Rectangle {
                            anchors.fill: parent
                            scale: 1.01
                            radius: 15
                            color: "transparent"
                            border.width: 3
                            layer.enabled: true
                            layer.effect: MultiEffect {
                                blurEnabled: true
                                blur:0.6
                            }
                            BorderColor{borderWidth: 2; radius: 15}
                        }
						HL_Button{id: max_air; width: 120; height: 100; radius: 15; visible: false}
                        ButtonControl {
                            width: 120; height: 100; source: "images/ac.png"; width_image: 50; height_image: 50; text_sub: "Tối đa"; text_direct: 40
							onClicked:{max_air.visible = checked}
						}
                    }
                }

                Column{
                    x: 1006; y: 120; spacing: 30
                    Rectangle{
                        width: 120; height: 100; color: "#3f6f6f6f"; radius: 15
                        BorderColor{radius: 15}
                        Rectangle {
                            anchors.fill: parent
                            scale: 1.01
                            radius: 15
                            color: "transparent"
                            border.width: 3
                            layer.enabled: true
                            layer.effect: MultiEffect {
                                blurEnabled: true
                                blur:0.6
                            }
                            BorderColor{borderWidth: 2; radius: 15}
                        }
						HL_Button{id: fresh_air;width: 120; height: 100; radius: 15; visible: !root.airrecir}
                        ButtonControl {
                            width: 120; height: 100; source: "images/fresh_air.png"; width_image: 60; height_image: 60; text_sub: "Gió ngoài"; text_direct: 40
							onClicked:{hvac.airRecir = !checked}
						}
                    }
                    Rectangle{
                        width: 120; height: 100; color: "#3f6f6f6f"; radius: 15
                        BorderColor{radius: 15}
                        Rectangle {
                            anchors.fill: parent
                            scale: 1.01
                            radius: 15
                            color: "transparent"
                            border.width: 3
                            layer.enabled: true
                            layer.effect: MultiEffect {
                                blurEnabled: true
                                blur:0.6
                            }
                            BorderColor{borderWidth: 2; radius: 15}
                        }
						HL_Button{id: ion; width: 120; height: 100; radius: 15; visible: false}
                        ButtonControl {
                            width: 120; height: 100; source: "images/icon.png"; width_image: 50; height_image: 50; text_sub: "Ion"; text_direct: 40
							onClicked:{ion.visible = checked}
						}
                    }
                    Rectangle{
                        width: 120; height: 100; color: "#3f6f6f6f"; radius: 15
                        BorderColor{radius: 15}
                        Rectangle {
                            anchors.fill: parent
                            scale: 1.01
                            radius: 15
                            color: "transparent"
                            border.width: 3
                            layer.enabled: true
                            layer.effect: MultiEffect {
                                blurEnabled: true
                                blur:0.6
                            }
                            BorderColor{borderWidth: 2; radius: 15}
                        }
						HL_Button{id: sync;width: 120; height: 100; radius: 15; visible: false}
                        ButtonControl {
                            width: 120; height: 100; source: "images/thermometer.png"; width_image: 50; height_image: 50; text_sub: "Đồng bộ"; text_direct: 40
							onClicked:{sync.visible = checked; hvac.syncTemp = checked}
						}
                    }
                }

                WindFlowShader {
                    id: windflow
                    x: 430; y: root.airdistribution === "MIDDLE" ? 125 : (root.airdistribution === "UP" ? 69 : 181); width: 420; height: 140
                    readonly property real fanRatio: fanSlider.to > fanSlider.from
                                                         ? (root.level_fan - fanSlider.from)
                                                           / ((fanSlider.to - fanSlider.from) + 5)
                                                         : 0
                    strandCount: 8
                    spread: 7.5
                    ampMain: 12
                    ampDetail: 8
                    thickness: 15
                    glowScale: 0
                    brightness: 0.6
                    speed: 0.2
                    opacity: fanRatio
                }

                Rectangle{
                    x: 391; y: 120; width: 50; height: 50; color: "#3f6f6f6f"; radius: 25
                    BorderColor{radius: 25}
                    Rectangle {
                        anchors.fill: parent
                        scale: 1.01
                        radius: 25
                        color: "transparent"
                        border.width: 3
                        layer.enabled: true
                        layer.effect: MultiEffect {
                            blurEnabled: true
                            blur:0.6
                        }
                        BorderColor{borderWidth: 2; radius: 25}
                    }
                    HL_Button{width: 50; height: 50; radius: 25; radius_: 25; visible: root.airdistribution === "UP"; c1: "#0092ff"; c2: "#002e51"}
                    ButtonControl{
                        id: face; width: 50; height: 50; source: "images/face_outlet.png"; width_image: 40; height_image: 40; center: true
                        onClicked: root.airdistribution = "UP"
                    }
                }

                Rectangle{
                    x: 432; y: 176; width: 50; height: 50; color: "#3f6f6f6f"; radius: 25
                    BorderColor{radius: 25}
                    Rectangle {
                        anchors.fill: parent
                        scale: 1.01
                        radius: 25
                        color: "transparent"
                        border.width: 3
                        layer.enabled: true
                        layer.effect: MultiEffect {
                            blurEnabled: true
                            blur:0.6
                        }
                        BorderColor{borderWidth: 2; radius: 25}
                    }
                    HL_Button{width: 50; height: 50; radius: 25; radius_: 25; visible: root.airdistribution === "MIDDLE"; c1: "#0092ff"; c2: "#002e51"}
                    ButtonControl{
                        id: foot_face; width: 50; height: 50; source: "images/foot_face_outlet.png"; width_image: 40; height_image: 40; center: true
                        onClicked: root.airdistribution = "MIDDLE"
                    }
                }

                Rectangle{
                    x: 391; y: 232; width: 50; height: 50; color: "#3f6f6f6f"; radius: 25
                    BorderColor{radius: 25}
                    Rectangle {
                        anchors.fill: parent
                        scale: 1.01
                        radius: 25
                        color: "transparent"
                        border.width: 3
                        layer.enabled: true
                        layer.effect: MultiEffect {
                            blurEnabled: true
                            blur:0.6
                        }
                        BorderColor{borderWidth: 2; radius: 25}
                    }
                    HL_Button{width: 50; height: 50; radius: 25; radius_: 25; visible: root.airdistribution === "DOWN"; c1: "#0092ff"; c2: "#002e51"}
                    ButtonControl{
                        id: foot; width: 50; height: 50; source: "images/foot_outlet.png"; width_image: 40; height_image: 40; center: true
                        onClicked: root.airdistribution = "DOWN"
                    }
                }
			}
		}

		PageIndicator {
			id: indicator
			y: 20
			anchors.horizontalCenter: swipe.horizontalCenter
			count: swipe.count
			currentIndex: swipe.currentIndex
			delegate: Rectangle {
				height: 8
				width: index === indicator.currentIndex ? 32 : 8
				radius: height / 2

				color: index === indicator.currentIndex ? "#00E5FF" : "#FFFFFF"
				opacity: index === indicator.currentIndex ? 1.0 : 0.25

				Behavior on width { NumberAnimation { duration: 200 } }
				Behavior on opacity { NumberAnimation { duration: 200 } }
				Rectangle {
					anchors.fill: parent
					scale: 1.1
					color: "white"
					radius: 4
					layer.enabled: true
					layer.effect: MultiEffect {
						blurEnabled: true
						blur:0.6
					}
					BorderColor{borderWidth: 10; c1: "#00E5FF"; c2: "#00E5FF"; radius: 4}
				}
			}
		}
	}
}
