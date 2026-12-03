#include "mp3_header.h"

int validate_cla(int argc, char *argv[], struct MP3 *mp3)
{
	if (argc == 1)
	{
		printf(YELLOW "------------------------------------------------------------------------------\n" RESET);
		printf(RED "ERROR: ./a.out : INVALID ARGUMENTS\n" RESET);
		printf(YELLOW "USAGE : To view please pass like: ./a.out -v mp3filename\n" RESET);
		printf(YELLOW "To edit please pass like: ./a.out -e -t/-a/-A/-m/-y/-c changing_text mp3filename\n" RESET);
		printf(YELLOW "To get help pass like : ./a.out --help\n" RESET);
		printf(YELLOW "------------------------------------------------------------------------------\n" RESET);
		return 0;
	}

	if (strcmp(argv[1], "--help") == 0)
	{
		printf(YELLOW "------------------------------->HELP<-----------------------------------------\n" RESET);
		printf(CYAN "1. -v -> to view mp3 file contents\n" RESET);
		printf(CYAN "2. -e -> to edit mp3 file contents\n" RESET);
		printf(CYAN "\t\t2.1. -t -> to edit song title\n" RESET);
		printf(CYAN "\t\t2.2. -a -> to edit artist name\n" RESET);
		printf(CYAN "\t\t2.3. -A -> to edit album name\n" RESET);
		printf(CYAN "\t\t2.4. -y -> to edit year\n" RESET);
		printf(CYAN "\t\t2.5. -m -> to edit genre\n" RESET);
		printf(CYAN "\t\t2.6. -c -> to edit comment\n" RESET);
		printf(YELLOW "------------------------------------------------------------------------------\n" RESET);
		return 0;
	}

	if (!strcmp(argv[1], "-v"))
	{
		// checking whether the required arguments are passed.
		if (argc != 3)
		{
			printf(RED "ERROR: ./a.out : INVALID ARGUMENTS\n" RESET);
			printf(YELLOW "USAGE : To view please pass like: ./a.out -v mp3filename\n" RESET);
			return 0;
		}

		// checking whether the given file has .mp3 extension.
		if (strlen(argv[2]) < 4 || strcmp(argv[2] + strlen(argv[2]) - 4, ".mp3") != 0)
		{
			printf(RED "ERROR: Invalid file format. Please provide a valid .mp3 file\n" RESET);
			return 0;
		}

		// checking whether the MP3 file is opened successfully.
		if ((mp3->org_mp3_fptr = fopen(argv[2], "rb")) == NULL)
		{
			printf(RED "ERROR: Unable to open the file %s\n" RESET, argv[2]);
			return 0;
		}

		mp3->mp3_filename = argv[2];

		return VIEW;
	}

	if (!strcmp(argv[1], "-e"))
	{
		// checking whether the required arguments are passed.
		if (argc != 5)
		{
			printf(RED "ERROR: ./a.out : INVALID ARGUMENTS\n" RESET);
			printf(YELLOW "USAGE : To edit please pass like: ./a.out -e -t/-a/-A/-m/-y/-c changing_text mp3filename\n" RESET);
			return 0;
		}


		// checking whether the edit option is valid.
		if (argv[2][0] != '-' || (argv[2][1] != 't' && argv[2][1] != 'a' && argv[2][1] != 'A' && argv[2][1] != 'y' && argv[2][1] != 'C' && argv[2][1] != 'c'))
		{
			printf(RED "ERROR: ./a.out : INVALID ARGUMENTS\n" RESET);
			printf(YELLOW "USAGE : To edit please pass like: ./a.out -e -t/-a/-A/-C/-y/-c changing_text mp3filename\n" RESET);
			return 0;
		}

		//strcpy(mp3->edit_option, argv[2]);


		if(argv[3][0] == '-')
		{
			printf(RED "ERROR: ./a.out : INVALID ARGUMENTS\n" RESET);
			printf(YELLOW "USAGE : To edit please pass like: ./a.out -e -t/-a/-A/-C/-y/-c changing_text mp3filename\n" RESET);
			return 0;
		}

		// storing edit option and changing text.
			mp3->edit_option = argv[2];
			mp3->changing_text = argv[3];

		// checking whether the MP3 filename has a valid extension.
		if (strlen(argv[4]) < 4 || strcmp(argv[4] + strlen(argv[4]) - 4, ".mp3") != 0)
		{
			printf(RED "ERROR: Invalid file format. Please provide a valid .mp3 file\n" RESET);
			return 0;
		}

		// checking whether the MP3 file is opened successfully.
		if ((mp3->org_mp3_fptr = fopen(argv[4], "rb")) == NULL)
		{
			printf(RED "ERROR: Unable to open the file %s\n" RESET, argv[4]);
			return 0;
		}

		mp3->mp3_filename = argv[4];

		return EDIT;
	}

	// displaying an error message for an invalid operation.
	printf(RED "ERROR: INVALID OPERATION\n" RESET);
	printf(YELLOW "USAGE: ./a.out --help\n" RESET);

	return 0;
}