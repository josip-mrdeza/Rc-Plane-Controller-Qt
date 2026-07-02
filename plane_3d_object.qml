import QtQuick
import QtQuick3D
import QtQuick3D.Helpers

Item {
    id: root
    width: 800
    height: 600

    property vector3d planeRotation: Qt.vector3d(0, 0, 90)

    function setplaneRotation(x, y, z) {
        planeRotation = Qt.vector3d(x, y, z)
    }

    View3D {
        id: view
        anchors.fill: parent
        camera: cam

        environment: SceneEnvironment {
            backgroundMode: SceneEnvironment.Color
            clearColor: "#222222"

            // InfiniteGrid is added here inside the environment in Qt 6
            InfiniteGrid {
                gridInterval: 25 // Distance between the grid lines
                visible: true
                gridAxes: true
            }
        }

        PerspectiveCamera {
            id: cam
            position: Qt.vector3d(300, 150, 250)
            eulerRotation: Qt.vector3d(-20, 45, 0)
        }

        DirectionalLight {
            eulerRotation: Qt.vector3d(-30, 30, 0)
            brightness: 1.0
        }

        Model {
            id: plane
            source: "C:\\Users\\joki\\Downloads\\out\\meshes\\catia_mesh.mesh"
            position: Qt.vector3d(0, 0, 0)
            scale: Qt.vector3d(1,1,1)
            eulerRotation: planeBackend.planeRotation

            materials: [
                PrincipledMaterial {
                    baseColor: "white"
                    lighting: PrincipledMaterial.FragmentLighting
                    roughness: 1
                    metalness: 0
                }
            ]
        }
    }
}
