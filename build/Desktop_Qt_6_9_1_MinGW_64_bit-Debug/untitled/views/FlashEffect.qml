import QtQuick 2.15

// Flash effect for screenshot
Rectangle {
    id: flashEffect
    anchors.fill: parent
    color: "white"
    opacity: 0
    z: 2000
    visible: false

    function startFlash() {
        flashAnimation.start()
    }

    PropertyAnimation {
        id: flashAnimation
        target: flashEffect
        property: "opacity"
        from: 0.8
        to: 0
        duration: 200

        onStarted: {
            flashEffect.visible = true
        }

        onFinished: {
            flashEffect.visible = false
        }
    }
}
