enable_testing()

set(ControlSources
    ${CMAKE_SOURCE_DIR}/src/control/Game.cpp
    ${CMAKE_SOURCE_DIR}/src/control/AlienController.cpp
    ${CMAKE_SOURCE_DIR}/src/control/AlliedLaserController.cpp
    ${CMAKE_SOURCE_DIR}/src/control/EnemyLaserController.cpp
    ${CMAKE_SOURCE_DIR}/src/control/PlayerController.cpp
    ${CMAKE_SOURCE_DIR}/src/control/PowerUpController.cpp
    ${CMAKE_SOURCE_DIR}/src/control/SpacecraftController.cpp
    ${CMAKE_SOURCE_DIR}/src/control/TextController.cpp
    ${CMAKE_SOURCE_DIR}/src/control/TextureManager.cpp
    )

set(ModelSources
    ${CMAKE_SOURCE_DIR}/src/model/Alien.cpp
    ${CMAKE_SOURCE_DIR}/src/model/EnemyLaser.cpp
    ${CMAKE_SOURCE_DIR}/src/model/AlliedLaser.cpp
    ${CMAKE_SOURCE_DIR}/src/model/Player.cpp
    ${CMAKE_SOURCE_DIR}/src/model/PowerUp.cpp
    )

set(ViewSources
    ${CMAKE_SOURCE_DIR}/src/view/Layer.cpp
    )

set(TestSources
    ${CMAKE_CURRENT_SOURCE_DIR}/model/GameTest.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/model/AlienTest.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/model/LaserTest.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/model/PlayerTest.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/model/PowerUpTest.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/model/SpacecraftTest.cpp

    ${CMAKE_CURRENT_SOURCE_DIR}/control/AlienControllerTest.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/control/AlliedLaserControllerTest.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/control/EnemyLaserControllerTest.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/control/PlayerControllerTest.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/control/PowerUpControllerTest.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/control/SpacecraftControllerTest.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/control/TextControllerTest.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/control/TextureManagerTest.cpp
    )

add_executable(Test
    ${ModelSources}
    ${ControlSources}
    ${ViewSources}
    ${TestSources}
    )
