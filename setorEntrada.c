/*
(pt-br)
Esse código tem a finalidade de informar qual será o setor de aproximação para a execução de uma orbita

desenvolvido por Gibran Silva - gibran.cas.aero@gmail.com

(en)
This code has the purpose to tell what will be the approach for circuit execution

developed by Gibran Silva - gibran.cas.aero@gmail.com
*/

#include <stdio.h>
/*
 (pt-br)Essa função abaixo irá verificar se o elemento existe dentro de um array
 (en)The function below will verify if the element exists inside array
*/

int verArray(int arr[], int num, int qte){
  /*
    (pt-br)
    onde:
    num = o argumento a ser pesquisado dentro de um array
    qte = num de elementos do vetor

    (en)
    where:
    num = the parameter to be searched inside an array
    qte = quantity of vector elements
  */
  int ii;
  int sta;
  for(ii=0; ii<qte; ii++){
    if(arr[ii] == num){
      sta = 1;
      break;
    }else if(ii==(qte-1)){
      sta = 0;
      break;
    }
  }
  return sta;
}

int montaVetor(int rAprox, int rumAprox, int tpo){
  int direta, paralela, deslocada;
  int fimDireta;
  int com_pa, com_de, com_di;
  /*
    (pt-br)
    0 para órbita padrão e 1 para órbita não padrao

    (en)
    0 to standart orbit and 1 to non standart orbit
  */
  switch(tpo){
    case 0:
      /*OK!!!!*/
      fimDireta = ((rAprox + 110)>360) ? ((rAprox + 110)-360) : (rAprox + 110);
      deslocada = ((fimDireta + 70)>360) ? ((fimDireta + 70)-360) : (fimDireta + 70);
      paralela = ((deslocada + 110)>360) ? ((deslocada + 110)-360) : (deslocada + 110);
      com_pa = deslocada;
      com_de = fimDireta;
    break;
    case 1:
      /*OK!!!!!*/
      fimDireta = ((rAprox + 70)>360) ? ((rAprox + 70)-360) : (rAprox + 70);
      paralela = ((fimDireta + 110)>360) ? ((fimDireta + 110)-360) : (fimDireta + 110);
      deslocada = ((paralela + 70)>360) ? ((paralela + 70)-360) : (paralela + 70);
      com_pa = fimDireta;
      com_de = paralela;
    break;
  }
  direta = ((fimDireta + 180)>360) ? ((fimDireta + 180)-360) : (fimDireta + 180);
  com_di = direta;


  /*
  (pt-br) monto range de valores
  (en) setting up values range
  */
  /*setor direta - direct sector*/
  int di, auxDireta;
  auxDireta = com_di;
  int faixaDireta[180];
  for(di = 0; di<180; di++){
    auxDireta = (auxDireta >= 360) ? (auxDireta - 360) : (auxDireta);
    faixaDireta[di] = auxDireta;
    auxDireta = auxDireta + 1;
  }
  /*setor paralelo - parallel*/
  int pa, auxParalela;
  auxParalela = com_pa;
  int faixaParalela[110];
  for(pa = 0; pa < 110; pa++){
    auxParalela = (auxParalela >= 360) ? (auxParalela - 360) : (auxParalela);
    faixaParalela[pa] = auxParalela;
    auxParalela = auxParalela + 1;
  }
  /*setor deslocada - teardrop*/
  int de, auxDeslocada;
  auxDeslocada = com_de;
  int faixaDeslocada[70];
  for(de = 0; de < 70; de++){
    auxDeslocada = (auxDeslocada >= 360) ? (auxDeslocada - 360) : (auxDeslocada);
    faixaDeslocada[de] = auxDeslocada;
    auxDeslocada = auxDeslocada + 1;
  }

  int st;
  st = verArray(faixaDireta, rumAprox, 180);
  if(st == 1){
    printf("setor direta \n");
  }else if(st ==0){
    st = verArray(faixaDeslocada, rumAprox, 70);
    if(st == 1){
      printf("setor deslocada \n");
    }else if( st != 1){
      st = verArray(faixaParalela, rumAprox, 110);
      printf("setor paralelo \n");
    }
  }

  printf("teste para saber o range: \n");
  printf("setor paralelo: %d ateh %d \n", fimDireta, paralela); //parallel
  printf("setor deslocada: %d ateh %d \n", paralela, deslocada); //teardrop
  printf("setor direta: %d ateh %d \n", direta, fimDireta); //direct
}

int main(){
  int rAprox, pAprox, tpo;
  printf("informe o rumo de aproximacao do fixo \n"); // type the magnetic heading of reference
  scanf("%d", &rAprox);
  printf("\n informe seu rumo de aproximacao \n"); // type your approach heading
  scanf("%d", &pAprox);
  printf("\n informe o tipo de sua orbita: 0 para orbita padrao e 1 para orbita nao padrao \n"); // type the orbit 0 for clockwise and 1 for counter clockwise.
  scanf("%d", &tpo);
  montaVetor(rAprox, pAprox, tpo);
}
