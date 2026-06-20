on a very deep level all that your programme does is 
manipulate the memory that it has got using the 
ram as an auxillary space..
but to access this hardware you have to pass thorugh
the os..os authorizes a programme and what can it do..
to manipulate the hardware it gives the prgramee and api..now 
there are two modes in the os the kernel mode and the user mode..since application programs for security
reasons run in user mode the operatin system has 
to provide them with the neccessary api so that it
can also do changes in the hardware..that set of api
is called syscalls..

syscalls:-


for process management:
pid p1=fork(); returns 0 if it is child,for parent
it retunr the pid of the child procecss pid.

used in pair wiht wait(pid,&statloc,opts); parent waits utill the child process terminates..when it termiantes the 

address pointed by statloc stores the childs 
terminatoin status..{noraml ,abnoraml,exit value}..

execve..
fork join pools..
signallings.
man command to know about system calls

for signal handling:
->unrealted process cant signal one another.
 

 for file management:
 fd=number to name file..
 fd=create("name",permission)
 0751 ->0 means octal.. 751 (for example permission)
 owner groups..
 lseek();
 dev folder in linux













#1 improvement 
Some production servers do something smarter:
server_addr.sin_port = htons(0);
Port 0 means:
OS, pick any free port for me.
Then later:
getsockname(...)
can tell you which port was assigned.
But your proxy does not do that; it requires the specified port (or default 8080) to be available.


