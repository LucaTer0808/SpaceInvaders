# Model
set(ModelSources
    ${CMAKE_CURRENT_SOURCE_DIR}/model/Alien.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/model/AlienLaser.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/model/EnemyLaser.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/model/Laser.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/model/ObjectOnScreen
    ${CMAKE_CURRENT_SOURCE_DIR}/model/Player.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/model/PowerUp.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/model/Spacecraft.cpp
    )

# Controller
set(ControlSources
    ${CMAKE_CURRENT_SOURCE_DIR}/control/Game.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/control/SpacecraftController.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/control/TextureManager.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/control/EnemyLaserManager.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/control/AlliedLaserManager.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/control/PowerUpController.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/control/AlienController.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/control/PlayerController.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/control/GameController.cpp
    )

# View
set(ViewSources
    ${CMAKE_CURRENT_SOURCE_DIR}/view/Layer.cpp
    )

# add src code to target
add_executable(SpaceInvaders
        ${ModelSources}
        ${ControlSources}
        ${ViewSources}
        ${CMAKE_CURRENT_SOURCE_DIR}/main.cpp
        )