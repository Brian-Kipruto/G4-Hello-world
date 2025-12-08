# A virtual Approach to the Optimization of Graded z shielding - Brian Kipruto

## 1. Why "Stopping power is not enough"
When it comes to radiation shielding, the go to is often just, add more Pb. Ok, for Gamma rays, this works ok because Pb is dense and has a high Z but when shielding against high energy charged particle radiation,for example electrons, this strategy back fires because of how charged particulate radiation interacts with matter. Charged particulate radiation interacts with matter mainly through three ways:
 1. **Bremmstrahlung** - Also known as "Braking radiation", here, fast electrons are deflected as they pass close to an atoms nucleus due to coulombic forces releasing high-energy x-ray photons in the process(Bremsstrahlung/braking radiation). This dominates for materials with High Z. I'll show you why in a bit. 
 2. **Ionization** -  This is collisional loss and you cant talk about Ionization without hearing about ***Excitation***. In Ionization, a fast moving electron crashes into atomic electrons , knocking them out of orbit and this creates **"delta rays"** in the process. They eventually loose energy gradually but the ejected electrons have the potential to further ionize other atoms. This dominates materials with a low Z. I will also show you why in a few.
 3. **Excitation** - In less-close encounters, energy is transferred to an orbital electron, raising it to a higher energy shell without ejecting it from the atom. The atom then returns to its normal state by emitting a low-energy photon (e.g., visible light, UV, or X-rays).

Theres a fourth one but thats a whole other can of worms **Nuclear reactions**. Here, high-energy charged particles can interact directly with the nucleus, potentially causing nuclear reactions, though this is less common than electron interactions, when it happens though, nuclear physics is born😂 and here im just talking about shielding.

So anyway, **The trap** in shielding is that if you block a high-energy electron beam with a single layer of Lead, the electrons will violently decelerate, cinverting their kinetic energy into a shower of highly penetrating X-rays, Essentially, we turn our shield into an X-ray generator. 

### Small detour
So i told you id tell you why Bremsstrahlung dominates materials with highZ and delta rays materials with low Z. It all comes down to this sweet formula that I have really come to love, The Bethe-Bloche formula. Its the master equation that describes the rate of energy loss of a heavily charged particle as it passes through a material. In other words, ***"it essentially tells you how effectively a material is able to shield incoming heavily charged particles"***. 

It might look a little intimidating at first but if you break it down into three parts it starts to make sense:
  - The constants
  - Incident particle behaviour
  - relativistic corrections

$$-\frac{dE}{dX} = (4\pi Nr^2_{e}m_{e}C^2 \frac{Z}{A}) (\frac{Z^2}{\beta^2}) \left[ \frac{1}{2} \ln \left( \frac{2m_{e}C^2\beta^2 \gamma^2T_{max}}{I^2} \right)-\beta^2- \frac{δ}{2}-\frac{C_{s}}{Z} \right]$$

At this point though, to show you what I wanted to show you we are only interested in the 2nd part, **incident particle behaviour** $(\frac{Z^2}{\beta^2})$ and the last part of the **setup part** $\frac{Z}{A}$

1. **The charge number (z)**, in units of elementary charge e,  of the incident particle a dimensionless integer representing how many elementary charges a particle carries. see more on constant charges charge numbers and units of e.

- In part 2 of the formula however, it is written as $Z^2$  implying the square of the particles charge. This is a constant for a given particle type. e.g for a proton Z=1 therefore $z^2$ = 1, for an alpha particle  z=2 therefor $z^2$ = 4. It is important to note that from the Bethe-Bloche formula, **energy loss is directly proportional to this square of the charge. That is, a higher charge means a stronger electric field and more interactions.**
- **\(Z\) dependence** - The rate of energy loss due to bremsstrahlung is approximately proportional to \(Z^{2}\) (or sometimes \(Z^{n}\) where \(n\approx 1\) to 2 depending on energy and specific conditions) and inversely proportional to the mass of the incident particle.
- **Bethe-Bloch connection** - the \(z^{2}\) dependence in the Bethe-Bloch formula is analogous to the \(Z\) dependence in the bremsstrahlung equation, highlighting the importance of the strength of the electric field in both interaction types.

2. **The $\frac {z} {A}$ term** - this term reflects the **"electron richness"** of a material or more scientifically, **the electron density per unit mass of the material** where:
       - Z =  atomic number, which is also equal to the number of electrons in a neutral atom
       - A = atomic mass (or mass number)
   - **High Z materials have more electrons _per volume (denser)_** - A chunk of lead has way more electrons in it than the same sized chunk of plastic (Low Z-density)

> **Low Z materials have more electrons _per mass_ (more electron rich by weight)** - This is the critical part. the $\frac{Z}{A}$ ratio actually decreases as Z increases. 
>         - Hydrogen (Z=1, A=1) its electron density per unit mass = Z/A =1
>         - Carbon (Z=6, A=12) its electron density per unit mass Z/A = 0.5
>         - Lead (Z=82, A=207) its electron density per unit mass Z/A = 0.4
>  Therefore, a Kilo of Hydrogen (or hydrogen rich material) would have more electrons than a kilogram of lead.

   - **Z dependence** - The Bethe-Bloch formula's collision stopping power is proportional to the electron density per unit mass (\(Z/A\)) of the material.
   - **Why Low Z** - Low Z materials (especially hydrogen-rich ones) have a higher \(Z/A\) ratio than high-\(Z\) materials (more electrons per kilogram). Therefore, a given mass of low-\(Z\) material is more "electron-rich" and more mass-efficient at producing the collisions that lead to delta rays and overall ionization.


## 2. The solution: Graded Z composites
To combaat this, Graded Z architectures have been proposed. These are multi-layered shields that orders materials by Z to exploit different interaction modes sequentially. For this **Hello World** simulation in particular, I am using a Pe/Pb/Al architecture. 

- Layer 1: Pe (Low Z & Hydrogen rich)
    - Slows down the primary electrons via ionization
    - Because the Z is low, Bremsstrahlung is minimized (remember **Bremsstrahlung is directly proportional to $z^2$**). The electrons in this case loose energy quietly.
 
- Layer 2: Pb (High Z & Dense)
    - Absorbs any residual electrons that may have passed the Pe Layer. More crucially, it stops any Bremsstrahlung that might have been generated in the first layer.
    - Pb acts as a photon sponge because since the electrons are now slower, they are less like ly to produce Brem.

- Layer 3: Al(Medium Z)
    _ this one is more for structural integrity and absorption of characteristic X-rays emitted by the Pb layer (Fluorescence).


## 3. Methodology
My methodology here is pretty simple. I intend to expand on this for my main project  but for now i just built a simple "**virtual prototyping tool**" to test the above hypotheses.

### Experimental setup
- **Geometry** - A 3 layer composite shield 3cm Pe, 1cm Pb & 1 cm Al
- **Detector** - A sensitive volume placed 5 cm behind the shield to record leakages
- **Source** - A particle gun firing mono-energetic electrons (e-) along the Z axis
- **Physics List** - I am using Geant 4s ==FTFP_BERT== which is a standard high energy physics list that handles EM & Hadronic processes.

### Simulation run

Iautomated the data generation, cause thats what I intend to do for my larger project. Used a Geant 4 macro file to test 3 distinct energies
1. 10 Mev as a "design" case
2. 50 MeV as a "stress" test
3. 100 MeV as a "failure" case. This was for extreme space radiation environments


## 4. Results & Analysis

Here is what I got. I collected data on 2 fronts, the energy deposited in the detector and psarticle flux. 

|incident energy|Leakage rate|Mean Energy Leak|Shield performance
|---|---|---|---|
|10 MeV|8.9%|0.08|**Excellent**. The Low-Z layer successfully slowed electrons below the critical energy of Lead.|
|50 MeV|94.7%|6.97|**Compromised**. The shield is overwhelmed; electrons still have too much energy hitting the Lead.|
|100 MeV|99.2%|22.01|**Catastrophic**. The shield acted as a shower/X-ray generator, multiplying the radiation.|


**key finding** - This data validated the graded Z theory. at 10 MeV, the shield was highly effective while at 100 MeV, there was a ""shower of x-rays" confirming that a 1cm high Z layer is insufficient for such high energies leading to the creation of a cascade of secondary electrons. 

<img src="./Images/10_MeV.jpeg" alt="1000 electrons at 10MeV (mono-energetic)" width="500"/>

<img src="./Images/100_MeV.jpeg" alt="1000 electrons at 100 MeV(Mono-energetic)" width="500"/>

<img src="./Images/Pe_Pb_Al_shield_configuration.jpeg" alt="Pe/PB/Al shield configuration" width="500"/>

(A graph of the flux vs incident energy would look like this)
<img src="./Images/graph1.png" alt="Pe/PB/Al shield configuration" width="500"/>


## 5. Conclusion: paving the way for novel Graded-Z architectures

This "Hello world" shielding sim project serves asa foundation to my creating of a "virtual design tool". By intergrating a more built upon version of this with machine learning, I intend to build a discovery platform that would be capable of identifying novel, non-intuitive shielding architectures that human intuition might overlook. 

This design tool will enable the navigation of massive combinatorial design spaces of **flexible graded-Z composites** optimizing not just for radiation attenuation but for weight, flexibility and secondary particle suppression simultaneously. Ultimately, this research aims to transition shielding development from a regime of slow empirical testings to one of rapid, computational discovery and thus accelerating the deployment of next generation composites for use in aerospace, medical and nuclear environments.
















