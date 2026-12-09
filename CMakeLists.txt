# LAG Inc. — Gestion de projets (sprint 4)
# Responsable : Bamba (intégration)
cmake_minimum_required(VERSION 3.16)
project(LAG_Gestion_Projets LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)

# Sources en UTF-8 (accents des textes affichés) : nécessaire avec MSVC sous Windows.
if(MSVC)
    add_compile_options(/utf-8)
endif()

find_package(Qt6 REQUIRED COMPONENTS Core Gui Widgets Sql Test)

# ---- Backend (Aziz) + connexion BD (Bamba) : sans interface graphique ----
set(BACKEND_SOURCES
    src/commun/BaseDeDonnees.cpp
    src/modele/Role.cpp
    src/modele/Securite.cpp
    src/dao/UtilisateurDao.cpp
    src/controleur/Session.cpp
    src/controleur/AuthControleur.cpp
    src/controleur/Routeur.cpp
    src/controleur/UtilisateurControleur.cpp
    src/dao/ProjetDao.cpp
    src/controleur/ProjetControleur.cpp
    src/modele/StatutTache.cpp
    src/dao/TacheDao.cpp
    src/controleur/TacheControleur.cpp
    src/dao/GabaritDao.cpp
    src/controleur/GabaritControleur.cpp
    src/dao/TempsDao.cpp
    src/controleur/TempsControleur.cpp
    src/controleur/ApprobationControleur.cpp
    src/controleur/SuiviControleur.cpp
)

add_library(lag_backend STATIC ${BACKEND_SOURCES})
target_include_directories(lag_backend PUBLIC src)
target_link_libraries(lag_backend PUBLIC Qt6::Core Qt6::Sql)

# ---- Interface (Babacar) ----
set(VUE_SOURCES
    src/vue/CarteKanban.cpp
    src/vue/ColonneKanban.cpp
    src/vue/KanbanTableau.cpp
    src/vue/Dialogues.cpp
    src/vue/EcranConnexion.cpp
    src/vue/EcranUtilisateurs.cpp
    src/vue/EcranProjets.cpp
    src/vue/EcranDetailProjet.cpp
    src/vue/FenetrePrincipale.cpp
    src/vue/GraphiqueBarres.cpp
    src/vue/GrilleSemaine.cpp
    src/vue/EcranMesTaches.cpp
    src/vue/EcranFeuilleTemps.cpp
    src/vue/EcranApprobations.cpp
    src/vue/EcranTableauBord.cpp
    src/vue/EcranModeles.cpp
)

add_library(lag_vue STATIC ${VUE_SOURCES})
target_link_libraries(lag_vue PUBLIC lag_backend Qt6::Widgets)

add_executable(lag_app WIN32 src/main.cpp)
target_link_libraries(lag_app PRIVATE lag_vue)

# ---- Tests (Bamba) ----
enable_testing()

function(lag_test nom)
    add_executable(${nom} tests/${nom}.cpp)
    target_include_directories(${nom} PRIVATE tests)
    target_link_libraries(${nom} PRIVATE lag_backend Qt6::Test)
    target_compile_definitions(${nom} PRIVATE LAG_SOURCE_DIR="${CMAKE_SOURCE_DIR}")
    add_test(NAME ${nom} COMMAND ${nom})
endfunction()

# Outil de captures d'écran (vérification visuelle de l'interface)
add_executable(capture_ecrans tests/capture_ecrans.cpp)
target_include_directories(capture_ecrans PRIVATE tests)
target_link_libraries(capture_ecrans PRIVATE lag_vue Qt6::Test)
target_compile_definitions(capture_ecrans PRIVATE LAG_SOURCE_DIR="${CMAKE_SOURCE_DIR}")

lag_test(test_bd)
lag_test(test_routeur)
lag_test(test_inscription)
lag_test(test_projets)
lag_test(test_taches)
lag_test(test_scenario_demo)
lag_test(test_sprint5)

# Test de l'interface Kanban (sans écran)
add_executable(test_kanban_vue tests/test_kanban_vue.cpp)
target_include_directories(test_kanban_vue PRIVATE tests)
target_link_libraries(test_kanban_vue PRIVATE lag_vue Qt6::Test)
target_compile_definitions(test_kanban_vue PRIVATE LAG_SOURCE_DIR="${CMAKE_SOURCE_DIR}")
add_test(NAME test_kanban_vue COMMAND test_kanban_vue)
