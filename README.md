# Pricing_project_2026

Bibliothèque C++ de pricing d'options européennes (vanilles et digitales), asiatiques et américaines, avec trois méthodes :

- **Black–Scholes** : formule fermée (`BlackScholesPricer`) ;
- **arbre binomial CRR** : récurrence à rebours et formule fermée (`CRRPricer`) ;
- **Monte Carlo** : simulation de trajectoires avec intervalle de confiance à 95 % (`BlackScholesMCPricer`).

## Organisation

```
include/   headers (.h)
src/       sources (.cpp)
tests/     fichiers de test
```

## Compiler et lancer

Prérequis : un compilateur C++17 (`g++` ou `clang++`), aucune bibliothèque externe.

Récupérer le projet :

```bash
git clone https://github.com/orel949/Pricing_project_2026.git
cd Pricing_project_2026
```

Le projet ne contient pas de `main()` : on compile toutes les sources avec un fichier de test, depuis la racine du dépôt.

```bash
g++ -std=c++17 -Iinclude src/*.cpp tests/test1.cpp -o test1 && ./test1
g++ -std=c++17 -Iinclude src/*.cpp tests/test2.cpp -o test2 && ./test2
g++ -std=c++17 -Iinclude src/*.cpp tests/test3.cpp -o test3 && ./test3
```

- `test1` : Black–Scholes, CRR, `BinaryTree` et options digitales ;
- `test2` : Monte Carlo (prend quelques secondes) ;
- `test3` : CRR comme approximation de Black–Scholes, et options américaines.

## Équipe 1 (premier groupe passé à l'oral)

PICHARD Aurélien / DEHE-COHEN Tom / MORIN Clémence / BERKOWICZ Anaïs
