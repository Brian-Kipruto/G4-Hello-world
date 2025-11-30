/*So in modern C++ which is multi threaded, and from the G4 docs, you cant just pass the 
PrimaryGeneratorAction directly to the run manager. we have to wrap it inside aN
ActionInitialization class */

#ifndef ActionInitialization_h
#define ActionInitialization_h 1

#include "G4VUserActionInitialization.hh"

class ActionInitialization: public G4VUserActionInitialization{
    public:
    ActionInitialization();
    virtual ~ActionInitialization();

    virtual void BuildForMaster() const;

    virtual void Build() const;// this method is called by every worker thread to set up its actions
};

#endif