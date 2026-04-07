#include "coders.h"

int main(int argc , char **argv)
{
	if(argc != 9)
	{
		write(1, "\n", 1);
		return (0);
	}
	int i = 1;
	while(i < 8)
	{
		if(ft_atoi(argv[i]) <= 0 || !positive(argv[i]))
		{
			printf("Error : invalide number");
			return(1);
		}
		i++;
	}
	if(get_scheduler(argv[8]) == -1)
	{
		printf("Error: scheduler must be fifo or edf\n");
		return (1);
	}
	return(0);

}