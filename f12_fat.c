#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <fcntl.h>
#include <unistd.h>
int main(int argc, char * argv[])
{
        if(argc != 2)
        {
                printf("Not enough arguments");
                return -1;
        }
        int fd = open(argv[1], O_RDONLY);
        if(fd == -1)
                return -1;
	uint8_t lowerByte, upperByte;
	uint16_t combined;
	for(int i = 0; i < 2880; i++)
	{
		memset(&combined, 0, 2);
		pread(fd, &lowerByte, 1, 512 + (3*i/2));
		pread(fd, &upperByte, 1, 512 + (3*i/2) + 1);
		if(i%2 == 0)
		{
			combined = ((uint16_t)(upperByte & 0x0F) << 8) | lowerByte;
		}
		else
		{
			combined = ((uint16_t) upperByte << 4) | ((lowerByte & 0xF0) >> 4);
		}
		printf("index %d (physical sector %d) is ", i, i + 31);
		if(combined == 0) printf("unused (0)\n");
		else if(combined >= 4080 && combined <= 4086) printf("reserved (%d)\n", combined);
		else if(combined == 4087) printf("bad (4087)\n");
		else if(combined >= 4086 && combined <= 4095) printf("last of file (%d)\n", combined);
		else printf("next link in file chain %d\n", combined);
	}
        return 0;
}
