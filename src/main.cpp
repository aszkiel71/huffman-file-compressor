#include <iostream>
#include <string>

#include "../include/compress.h"
#include "../include/decompress.h"

struct Arg{
    void printHelp() const{
        std::cout
        << "Usage: ./qcompress [options]\n"
        << "Options:\n"
        << " -c,  compress the input file\n"
        << " -d,  decompress the input file\n"
        << " -h,  show this help message\n";
    }

    void action(){
        if(help){
            printHelp();
        }
        if(compress){
            if(input_file.empty()){
                std::cout<<"Error: no input file\n";
            }
            else {
                std::cout<<"Compressing " << input_file << "\n";
                Compressor compressor;
                compressor.compress(input_file);
            }
        }
        else if(decompress){
            if(input_file.empty()){
                std::cout<<"Error: no input file\n";
            }
            else {
                std::cout<<"Decompressing " << input_file << "\n";
                Decompressor decompressor;
                decompressor.decompress(input_file);
            }
        }
    }

    bool help = false;
    bool compress = false;
    bool decompress = false;
    std::string input_file;

};

Arg parseArg(int argc, char* argv[]){
    Arg arg;
    for(int i = 1; i < argc; i++){
            std::string tmp_arg = argv[i];
            if(tmp_arg == "-c"){
                arg.compress = true; 
                i++;
                if(i < argc)
                    arg.input_file = argv[i];
            }
            else if(tmp_arg == "-d"){
                arg.decompress = true;
                i++;
                if(i < argc)
                    arg.input_file = argv[i];
            }
            else if(tmp_arg == "-h"){
                arg.help = true;
            }
            else{
                std::cout << "Unknown command\n";
                arg.printHelp();
            }
    }
    return arg;
}

int main(int argc, char* argv[]){
    Arg argm = parseArg(argc, argv);
    argm.action();


}