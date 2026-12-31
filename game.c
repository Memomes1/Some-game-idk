#include <stdio.h>
#include <conio.h>
#include <stdlib.h>
#include <time.h>

void point(int *xp, int *yp);
void obst(int *xo,int *yo);

int main() {
	//int-uri
    char v[20][100];
    int ex=-1,ey=-1;
    int xp=0,yp=0,xo=0,yo=0;
    int i,j,t=1;
    int x=10,y=50;
    int points=0;
	srand(time(NULL));
	//bordura
    for(i=0;i<20;i++){
    	v[i][0]='#';
    	v[i][99]='#';
    }
    for(i=0;i<100;i++){
    	v[0][i]='#';
    	v[19][i]='#';
    }
    //spatii goale
    for(i=0;i<20;i++){
    	for(j=0;j<100;j++){
    		if((i>0 && i<19) && (j>0 && j<99)){
    			v[i][j]=' ';
    		}
    	}
    }
    //obstacole si pct
    do{
   		obst(&xo,&yo);
   	}while((xo == x && yo == y) || (xo == xp && yo == yp));
   	
    v[xo][yo]='\225';
    
    do{
    	point(&xp,&yp);
    }while((xp == x && yp == y) || (xp == xo && yp == yo));
    
   	v[xp][yp]='@';
	v[x][y]='%';
	//game loop
    for(int time = 1000; time >0; time--){
		system("cls");
		//print bordura
		for(i=0;i<20;i++){
			for(j=0;j<100;j++){
				printf("%c",v[i][j]);
		    	if(j==99){
		   			printf("\n");
		   		}
		   	}
	   }
	   //stats
	   printf("Time left:%d\n",time);
	   printf("Points:%d\n",points);
	   //comenzi si conditii
	   if(points >=10){
	   		printf("You  won!\n");
	   		exit(1);
	   }
	   if(points ==-10){
	   		printf("You are in debt!");
	   		exit(0);
	   }
		char movement =_getch();
		if (movement == 'w' && x==1){
			printf("Game Over!\n");
			exit(1);
		}
		if (movement == 's' && x==18){
			printf("Game Over!\n");
			exit(1);
		}
		if (movement == 'd' && y==98){
			printf("Game Over!\n");
			exit(1);
		}
		if(movement == 'a' && y==1){
			printf("Game Over!\n");
			exit(1);
		}
		if(movement =='q'){
			printf("You quited!\n");
			exit(1);
		}
		if(movement =='p'){
			points+=2;
		}
		if(movement =='o'){
			time-=1000;
		}
		v[x][y]=' ';
		if (movement == 'w' && x>1){
	    	x--;
	    }else{
	    	if(movement == 's' && x<18){
	    		x++;
	    	}else{
	    		if(movement == 'a' && y>1){
	    			y--;
	    		}else{
	    			if(movement == 'd' && y <98){
	    				y++;
	    			}
	    		}
	    	}
		}
		if(v[x][y]=='\225' && !(x==xo && y==yo)){
			points-=1;
			do {
    			obst(&ex, &ey);
    		} while (v[ex][ey] != ' ');
    		v[ex][ey]='\225';
		}
		v[x][y]='%';
		//plasare pct si obstacole
		if (y == yp && x == xp) {
    		do{
      			point(&xp,&yp);
    		}while(v[xp][yp] != ' ');
   			v[xp][yp]='@';
   			points +=1;
		}
		if (y == yo && x == xo) {
   			do{
    			obst(&xo,&yo);
    		}while(v[x0][yo] != ' ');
    		v[xo][yo]='\225';
    		points-=1;
		}
		while (t < points) {
			do {
        		obst(&ex, &ey);
    		} while (v[ex][ey] != ' ');
    		v[ex][ey] = '\225';
    		t++;
		}
		// cond de lipsa de timp
		if(time <= 0){
			printf("Time ran out!");
			exit(0);
		}
	}
}
//alocare pozitie random pct si obst
void point(int *xp,int *yp){
	*xp= (rand()%18)+1;
	*yp= (rand()%98)+1;	
}
void obst(int *xo, int *yo){
	*xo=(rand()%18)+1;
	*yo=(rand()%98)+1;
}
