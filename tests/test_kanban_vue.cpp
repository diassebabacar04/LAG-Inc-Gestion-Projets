// Test de l'interface Kanban (Bamba) : un dépôt de carte passe par le contrôleur,
// change le statut en base et recharge le tableau. Fonctionne sans écran (offscreen).
#include <QApplication>
#include <QLabel>
#include <QMimeData>
#include <QPushButton>
#include "BdTest.h"
#include "controleur/AuthControleur.h"
#include "dao/TacheDao.h"
#include "vue/CarteKanban.h"
#include "vue/ColonneKanban.h"
#include "vue/EcranDetailProjet.h"

static ColonneKanban* colonne(QWidget* ecran, StatutTache s)
{
    for (ColonneKanban* c : ecran->findChildren<ColonneKanban*>()) {
        if (c->statut() == s) return c;
    }
    return nullptr;
}

static void deposer(ColonneKanban* c, int idTache)
{
    QMimeData mime;
    mime.setData("application/x-lag-tache", QByteArray::number(idTache));
    // Comme un vrai glisser : Qt n'envoie le dépôt qu'au widget qui a accepté l'entrée.
    QDragEnterEvent entree(QPoint(20, 20), Qt::MoveAction, &mime, Qt::LeftButton, Qt::NoModifier);
    QCoreApplication::sendEvent(c->viewport(), &entree);
    QDropEvent depot(QPointF(20, 20), Qt::MoveAction, &mime, Qt::LeftButton, Qt::NoModifier);
    QCoreApplication::sendEvent(c->viewport(), &depot);
}

class TestKanbanVue : public QObject {
    Q_OBJECT
private slots:
    void init()
    {
        QVERIFY(BdTest::preparer());
        AuthControleur().deconnecter();
    }

    void kanban_cinqColonnes_cartesAuBonEndroit()
    {
        QCOMPARE(AuthControleur().connecter("bdiasse@lag.com", "Demo123!"), ResultatConnexion::Succes);
        EcranDetailProjet ecran;
        QVERIFY(ecran.charger(1));
        QCOMPARE(ecran.findChildren<ColonneKanban*>().size(), 5);
        QCOMPARE(colonne(&ecran, StatutTache::Terminee)->count(), 3);
        QCOMPARE(colonne(&ecran, StatutTache::AFaire)->count(), 1);
        QCOMPARE(ecran.findChildren<CarteKanban*>().size(), 8);
    }

    void deposerCarte_changeStatutEtRecharge()
    {
        QCOMPARE(AuthControleur().connecter("bdiasse@lag.com", "Demo123!"), ResultatConnexion::Succes);
        EcranDetailProjet ecran;
        ecran.resize(1200, 700);
        ecran.show();
        QVERIFY(ecran.charger(1));

        deposer(colonne(&ecran, StatutTache::EnRevue), 8);   // « 3. Tests » : À faire -> En revue

        QTRY_COMPARE(TacheDao().trouver(8)->statut, StatutTache::EnRevue);
        QTRY_COMPARE(colonne(&ecran, StatutTache::EnRevue)->count(), 2);
        QCOMPARE(colonne(&ecran, StatutTache::AFaire)->count(), 0);
    }

    void employe_ajouterTacheCache()
    {
        QCOMPARE(AuthControleur().connecter("asylla@lag.com", "Demo123!"), ResultatConnexion::Succes);
        EcranDetailProjet ecran;
        ecran.show();
        QVERIFY(ecran.charger(1));
        for (QPushButton* b : ecran.findChildren<QPushButton*>()) {
            if (b->text() == "+ Ajouter une tâche") QVERIFY(!b->isVisible());
        }
        QVERIFY(!ecran.charger(3));   // PRJ-003 : pas visible pour l'employé
    }
};

int main(int argc, char* argv[])
{
    if (qEnvironmentVariableIsEmpty("QT_QPA_PLATFORM")) qputenv("QT_QPA_PLATFORM", "offscreen");
    QApplication app(argc, argv);
    TestKanbanVue t;
    return QTest::qExec(&t, argc, argv);
}

#include "test_kanban_vue.moc"
