#include <stdio.h>
#include <stdlib.h>
#include <math.h>

/*
 * Évalue la fonction g(x) = 3x^3 + x^2 - 27.
 */
double g(double x) {
	// TODO

    double gx = 3.0*pow(x,3.0)+pow(x,2)-27;
    //printf("valeur x: %lf valeur gx: %lf\n",x,gx);
    return gx;
}

/*
 * Renvoie 1 si x est positif ou nul, -1 si x est négatif.
 *
 * Attention aux erreurs d'arrondi : un nombre très proche de zéro
 * mais négatif doit être considéré comme zéro.
 */
int sign(double x) {
	// TODO
	//printf("Valeur x: %lf \n",x);
	double epsilon= 1e-10;

	if(fabs(x)<=epsilon){
	    return 1;
	}else if(x>0){
	    return 1;
	}
	return -1;
}

/*
 * Compte le nombre de changements de signe de g dans [low, high],
 * et stocke l'intégrale de g dans *integral.
 *
 * Renvoie le nombre de changements de signe.
 */
int study_function(double epsilon, double low, double high, double *integral) {
	// TODO :

	int counter_signe =0;


	double x1 =0.0;
	double x2=0.0;
	x1= g(low);

	while (low<=high){


	    low=low+epsilon;
	    *integral = x1*(epsilon)+*integral;
	    if(sign(x1)!=sign(g(low))){
	        counter_signe++;
	        x1=g(low);
	    }else {
	        x1= g(low);
	    }


	}

    //printf("counter signe : %d",counter_signe);
    //printf("valeur integral: %lf",*integral);
	return counter_signe;
}

/*
 * Affiche le nombre de changements de signe et l'intégrale.
 */
void print_study(double epsilon, double low, double high) {
	double integral = 0.0;
	int changes = study_function(epsilon, low, high, &integral);
	printf("Changements de signe : %d\n", changes);
	printf("Intégrale : %.3f\n", integral);
}

#ifndef TP8_TEST
/*
 * Effectue l’analyse de fonction.
 * Récupère en arguments, dans l’ordre, les bornes basses et hautes, et l’écart epsilon
 */
int main(int argc, char* argv[]) {

    if(argc<4){
        return -1;
    }
    double epsilon =0.0;
    double low =0.0;
    double high=0.0;


    low = strtod(argv[1],NULL);
    high= strtod(argv[2],NULL);
    epsilon= strtod(argv[3],NULL);

    print_study(epsilon, low, high);

	// TODO :
	// - Vérification des arguments
	// - Récupération des arguments de main (low, high et epsilon)
	// - Étudie la fonction : print_study(epsilon, low, high);

	return EXIT_SUCCESS;
}
#endif
