#include "process.hpp"
#include "ForkException.hpp"

#include <cstdlib>
#include <iostream>
#include <sys/types.h>


namespace cse4733
{

    process::process(std::shared_ptr<ISystemCalls> systemCalls,
                     std::string path,
                     const std::vector<std::string> &args)
        : processId(-1),
          executablePath(std::move(path)),
          sysCalls(std::move(systemCalls)),
          errorMessage("(none)")
    {

        for (const auto &arg : args)
        {
            arguments.push_back(const_cast<char *>(arg.c_str()));
        }
        arguments.push_back(nullptr);
    }

    auto process::execute() -> bool
    {
        std::optional<pid_t> pid = sysCalls->Fork();

        if(!pid.has_value()){
            errorMessage = "Fork has failed";
            fprintf(stderr, "Fork has failed\n");
            return false;
        }


        if(pid.value() == 0){
            executeChildProcess();
            return false;
        }
        else{
            executeParentProcess(pid.value());
            return true;
        }
        // TODO:
        // Call the system fork function to create a child process
        // IF the fork fails, display an error message and return false
        // IF the fork succeeds, check if this is the child process or the parent process
        //   IF the child:
        //     Execute the child process logic
        //     Return false to indicate that this is the child process
        //   ELSE the parent:
        //     Execute the parent process logic
        //     Return true to indicate that this is the parent process and the child process was created successfully
        return false;
    }

    void process::executeChildProcess()
    {
        printf("Child: %d\n", (int)sysCalls->Getpid());
        printf("Parent: %d\n", (int)sysCalls->Getppid());

        sysCalls->Execvp(executablePath.c_str(), arguments)
        
        errorMessage = "Execvp failed";

        fprintf(stderr, "Execvp failed, program was not executed\n");

        exit(1);
        // TODO:
        //   Print the child process ID
        //   Print the parent process ID
        //   Execute the given program with the provided arguments
        //   Should Execvp return (if it does?) then print an error message and exit
    }

    void process::executeParentProcess(pid_t pid)
    {

        processId = pid;

        printf("Parent: %d\n", (int)sysCalls->Getpid());

        printf("Child: %d\n", (int)pid);

        // TODO:
        //   Store the child process ID
        //   Print the parent process ID
        //   Print the child process ID
    }

    void process::handleChildExitStatus(int status, pid_t pid)
    {
        if(WIFEXITED(status)){
            int exitStatus = WEXITSTATUS(status);

            printf("Child process %d exited with status %d\n", (int)pid, exitStatus);
        }
        else if(WIFSIGNALED(status)){

        }
        else {
            errorMessage = "Child did not terminate properly";
            fprintf(stderr, "Child process %d did not terminate properly\n", (int)pid);
        }


        // TODO:
        // Check if the child process terminated normally
        // IF the child process terminated normally
        //    Print a message with the child process ID with the exit status.
        // ELSE IF the child process did not terminate normally
        //    Print an error message with the child process ID
    }

    auto process::wait() -> std::optional<int>
    {   
        int status;

        std::optional<pid_t> pid = sysCalls->Waitpid(get_id(), &status, 0);

        if(!pid.has_value()){
            std::cerr<< "Failed to wait on child process.\n";
            return std::nullopt;  
        }
        else{
            return handleChildExitStatus(status);
        }


        // Declare a variable to hold the status of the child process
        // Use the Waitpid system call to wait for the child process to change state (e.g., to terminate)
        // Check if the Waitpid system call succeeded
        // If the Waitpid system call failed, print an error message and return std::nullopt
        // Else if the Waitpid system call succeeded, handle the child's exit status
        // Return the exit status of the child process
        return std::nullopt;
    }

    auto process::get_id() const -> pid_t
    {
        return this->processId;
    }

    auto process::getErrorMessage() const -> std::string
    {
        return errorMessage;
    }

} // namespace cse4733
