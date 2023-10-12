/*
 * Group 10
 *
 * Name: Vidhi Dhorajia, Dhruv Dalwadi 
 * NSID: ojk162, pzd905 
 * Student no:11331124, 11356773 
 * Course name: CMPT 332
 *
 */

#include<stdio.h>
#include<stdlib.h>
#include<os.h>
#include<time.h>
#include<list.h>

PROCESS await_for_input();
PROCESS await_for_UDP_datagram();
PROCESS print_to_screen();
PROCESS send_data();
PROCESS server_thread();

PROCESS await_for_input()
{
    printf("await_for_input function is calling through pthread.");
}

PROCESS await_for_UDP_datagram()
{
    printf("await_for_UDP_datagram function is calling through pthread.");
}

PROCESS print_to_screen()
{
    printf("print_to_screen function is calling through pthread.");
}

PROCESS send_data()
{
    printf("send_data function is calling through pthread.");
}

PROCESS server_thread()
{
    printf("server_thread function is calling through pthread.");
}

void mainp(int argc, char *argv[])
{
    PID await_input;
    PID await_UDP_datagram;
    PID print_screen;
    PID send;
    PID server;
    int my_port, reciever_port;
    char *machine_name;

    if(argc != 4)
    {
        printf("Please enter in this formate: portnumber machinename portnumber");
        exit(1);
    }

    my_port = atoi(argv[1]);
    machine_name = argv[2];
    reciever_port = atoi(argv[3]);

    if((my_port < 30001 || my_port > 40000) && (reciever_port < 30001 || reciever_port > 40000))
    {
        printf("Please choose port number between 30001 and 40000");
        exit(1);
    }

    printf("printing for testing: %s", machine_name);
    
    await_input = Create(await_for_input, 16000, "Reading Data from console", NULL, HIGH, USR);

    if(await_input == PNUL)
    {
        printf("Error occure during creating pthread.");
        exit(1);
    }

    await_UDP_datagram = Create(await_for_UDP_datagram, 16000, "Maintain UDP Datagram", NULL, HIGH, USR);
    
    if(await_UDP_datagram == PNUL)
    {
        printf("Error occure during creating pthread.");
        exit(1);
    }

    print_screen = Create(print_to_screen, 16000, "Print char to screen", NULL, HIGH, USR);
    
    if(print_screen == PNUL)
    {
        printf("Error occure during creating pthread.");
        exit(1);
    }
    
    send = Create(send_data, 16000, "send message to UNIX process", NULL, HIGH, USR);
    
    if(send == PNUL)
    {
        printf("Error occure during creating pthread.");
        exit(1);
    }

    server = Create(server_thread, 16000, "coordinate sending message", NULL, HIGH, USR);

    if(server == PNUL)
    {
        printf("Error occure during creating pthread.");
        exit(1);
    }

}
