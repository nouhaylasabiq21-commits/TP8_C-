#include<iostream>
using namespace std;
class SortieAudio {
public :
    virtual void ouvrir()=0;
    virtual void jouer(const std::string&)=0;
    virtual void fermer()=0;
    virtual ~SortieAudio() {
        cout << "Destructeur de SortieAudio " <<endl;
    }
    };
    class HautParleur: public SortieAudio{
    void ouvrir() override{
    cout<<"ouverture de peripherique  Haut parleur"<<endl;
    }
    void jouer (const std::string& music){
    cout<<"jouer en Haut parleur du : "<<music<<endl;
    }
    void fermer(){
    cout<<"fermeture de peripherique Haut parleur"<<endl;
    }
    };
    class CasqueBT : public SortieAudio{
void ouvrir() override{
    cout<<"ouverture de peripherique Casque BT"<<endl;
    }
    void jouer (const std::string& music){
    cout<<"jouer en Casque BT de la :"<<music<<endl;
    }
    void fermer(){
    cout<<"fermeture de peripherique Casque BT"<<endl;
    }
      };
    class SortieHDMI : public SortieAudio{
    void ouvrir() override{
    cout<<"ouverture de peripherique le HDMI"<<endl;
    }
    void jouer (const std::string& music){
    cout<<"jouer en HDMI du :"<<music<<endl;
    }
    void fermer(){
    cout<<"fermeture de peripherique HDMI"<<endl;
    }
    };
    void tester (SortieAudio* device){
    cout << "Test du peripherique " <<endl;
    device->ouvrir();
    device->jouer("music3");
    device->fermer();
    }
    int main(){
    const int nb=3;
    SortieAudio* peripheriques[nb];
    peripheriques[0]=new HautParleur;
    peripheriques[1]=new CasqueBT;
    peripheriques[2]=new SortieHDMI;
    for (int i=0;i<nb;i++){
        tester(peripheriques[i]);
    }
    return 0;
    }
