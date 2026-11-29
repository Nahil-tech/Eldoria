cmake_minimum_required(VERSION 3.10)
project(Eldoria)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(SRC_DIR ${PROJECT_SOURCE_DIR}/src)

# Sources principales (tout le monde)
file(GLOB_RECURSE ENGINE_SOURCES CONFIGURE_DEPENDS "${SRC_DIR}/*.cpp")
list(FILTER ENGINE_SOURCES EXCLUDE REGEX "main.cpp$")
list(FILTER ENGINE_SOURCES EXCLUDE REGEX "src/test/.*\\.cpp$")  # On exclut juste les tests pour la lib

# Headers
file(GLOB_RECURSE HEADERS CONFIGURE_DEPENDS "${SRC_DIR}/*.h")

# Création de la librairie principale
add_library(eldoria_lib ${ENGINE_SOURCES} ${HEADERS})

# SDL2 et SDL2_image
find_package(SDL2 REQUIRED)
find_package(SDL2_image REQUIRED)

target_include_directories(eldoria_lib PUBLIC
    ${SDL2_INCLUDE_DIRS}
    ${SDL2_IMAGE_INCLUDE_DIRS}
)

# On ajoute SDL2_ttf et SDL2_image en dur
target_link_libraries(eldoria_lib PUBLIC
    ${SDL2_LIBRARIES}
    ${SDL2_IMAGE_LIBRARIES}
    SDL2_image
    SDL2_ttf
)

# Gestion automatique des include directories pour tous les sous-dossiers récursifs
file(GLOB_RECURSE ALL_DIRS LIST_DIRECTORIES true "${SRC_DIR}/*")
set(INCLUDE_DIRS "")
foreach(DIR ${ALL_DIRS})
    if(IS_DIRECTORY "${DIR}")
        list(APPEND INCLUDE_DIRS "${DIR}")
    endif()
endforeach()
list(APPEND INCLUDE_DIRS "${SRC_DIR}")

target_include_directories(eldoria_lib PUBLIC ${INCLUDE_DIRS})

# Exécutable principal
add_executable(eldoria ${SRC_DIR}/main.cpp)
target_link_libraries(eldoria eldoria_lib ${SDL2_LIBRARIES} SDL2_image SDL2_ttf)
target_include_directories(eldoria PRIVATE ${INCLUDE_DIRS})

# Exécutables tests
file(GLOB TEST_SOURCES CONFIGURE_DEPENDS "${SRC_DIR}/test/*.cpp")

foreach(TEST_FILE ${TEST_SOURCES})
    get_filename_component(TEST_NAME ${TEST_FILE} NAME_WE)
    add_executable(${TEST_NAME} ${TEST_FILE})
    
    # Lien avec les librairies graphiques pour les tests
    target_link_libraries(${TEST_NAME} PRIVATE eldoria_lib ${SDL2_LIBRARIES} SDL2_image SDL2_ttf)
    
    target_include_directories(${TEST_NAME} PRIVATE ${INCLUDE_DIRS})
endforeach()

# Dossier de sortie pour tous les exécutables
set_target_properties(eldoria_lib eldoria
    PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${PROJECT_SOURCE_DIR}/build
)