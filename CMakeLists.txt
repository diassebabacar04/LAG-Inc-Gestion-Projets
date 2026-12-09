# LAG Inc. — Gestion de projets (sprint 3, #47)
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
)

add_library(lag_backend STATIC ${BACKEND_SOURCES})
target_include_directories(lag_backend PUBLIC src)
target_link_libraries(lag_backend PUBLIC Qt6::Core Qt6::Sql)

# ---- Interface (Babacar) ----
set(VUE_SOURCES
    src/vue/EcranConnexion.cpp
    src/vue/EcranMaquette.cpp
    src/vue/FenetrePrincipale.cpp
)

add_executable(lag_app src/main.cpp ${VUE_SOURCES})
target_link_libraries(lag_app PRIVATE lag_backend Qt6::Widgets)

# ---- Tests (Bamba) ----
enable_testing()

function(lag_test nom)
    add_executable(${nom} tests/${nom}.cpp)
    target_include_directories(${nom} PRIVATE tests)
    target_link_libraries(${nom} PRIVATE lag_backend Qt6::Test)
    target_compile_definitions(${nom} PRIVATE LAG_SOURCE_DIR="${CMAKE_SOURCE_DIR}")
    add_test(NAME ${nom} COMMAND ${nom})
endfunction()

lag_test(test_liaison_bd)
lag_test(test_routeur)   # écrit par Aziz (backend)
