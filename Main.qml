import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import immichclient
import QtCore

Window {
    id: window
    width: 700
    height: 480
    visible: true
    title: qsTr("Immich Client")

    ImmichDownloader {
        id: downloader
        // Catch the status messages emitted from C++
        onStatusMessage: function (msg) {
            statusLabel.text = msg
        }
    }

    Settings {
        id: settings
        property alias width: window.width
        property alias height: window.height
    }

    RowLayout {
        anchors.fill: parent
        anchors.margins: 20
        spacing: 15

        ColumnLayout {
            Layout.maximumWidth: 200

            Label {
                text: "Immich Desktop"
                font.pixelSize: 22
                font.bold: true
            }

            TextField {
                id: serverInput
                Layout.fillWidth: true
                placeholderText: "Server URL (e.g. http://192.168.1.10:2283)"
            }

            TextField {
                id: apiKeyInput
                Layout.fillWidth: true
                placeholderText: "Immich API Key"
                echoMode: TextInput.Password
            }

            Button {
                text: "Save Server Info"
                Layout.fillWidth: true
                onClicked: {
                    // Trigger the C++ network cascade
                    downloader.setServerInfo(serverInput.text, apiKeyInput.text)
                }
            }

            MenuSeparator {
                padding: 0
                topPadding: 12
                bottomPadding: 12
                contentItem: Rectangle {
                    implicitWidth: 200
                    implicitHeight: 1
                    color: "#1E000000"
                }
            }


            TextField {
                id: albumInput
                Layout.fillWidth: true
                placeholderText: "Target Album Name"
            }

            Button {
                text: "Download images"
                Layout.fillWidth: true
                onClicked: {
                    // Trigger the C++ network cascade
                    downloader.fetchAlbum(albumInput.text)
                }
            }

            Button {
                text: "Load existing images"
                Layout.fillWidth: true
                onClicked: {
                    downloader.loadAssets()
                }
            }

            MenuSeparator {
                padding: 0
                topPadding: 12
                bottomPadding: 12
                contentItem: Rectangle {
                    implicitWidth: 200
                    implicitHeight: 1
                    color: "#1E000000"
                }
            }

            Text {
                id: statusLabel
                text: "Ready"
                Layout.fillWidth: true
                horizontalAlignment: Text.AlignHCenter
            }
        }

        ColumnLayout {
            // Display the images as they arrive
            GridView {
                Layout.fillWidth: true
                Layout.fillHeight: true
                cellWidth: 150
                cellHeight: 150
                clip: true

                // The model is directly tied to our C++ QStringList property
                model: downloader.downloadedImages

                delegate: Rectangle {
                    width: 140
                    height: 140

                    Button {
                        anchors.fill: parent

                        Image {
                            anchors.fill: parent
                            // modelData represents the file path string in a QStringList
                            source: modelData
                            fillMode: Image.PreserveAspectCrop
                            asynchronous: true
                        }

                        onClicked: {
                            var window = child_window_comp.createObject("root", { "url": modelData });

                            if (window !== null) {
                                window.show();
                            } else {
                                console.log("Error creating window");
                            }
                        }
                    }
                    Component {
                        id: child_window_comp
                        // is there a way to load a different Video component?
                        Loader {
                            source: modelData.contains(".mp4") ? "Photo.qml" : "Video.qml"
                        }
                    }
                }

                ScrollBar.vertical: ScrollBar { }
            }
        }
    }
}
