#include <fstream>
#include <algorithm>
#include <vector>
#include <string>
#include <cmath>
#include <cassert>

#include "Reader.h"
#include "Typedefs.h"

/* NEED WORK, DO NOT USE AS IS. 
 * 
 * 
 * 
 * */

class CSV_Reader : public Reader {
public :
    int get_dimension() {return dimension;}
    int get_num_particles() {return nparticles ;}
    virtual double * get_data([[maybe_unused]] DataValue datavalue, [[maybe_unused]] int dd, [[maybe_unused]] std::string name="") {return nullptr ; } 
    
    int dimension ;
    int nparticles ; 
    std::ifstream file_in ; 
    
    void reset()
    {
        file_in.clear(); 
        file_in.seekg(0); 
        curts=0 ; 
    }
    
    v2d data ; 
    std::vector<std::string> header ; 
    std::string path ; 
    int numts ; 
    
    CSV_Reader(std::string ppath) 
    {
        path = ppath ;
        std::size_t found = path.find_last_of(".");
        if (path.substr(found+1)!="csv")
            printf("WARN: Unexpected csv file extension\n") ;  

        auto actualcpppath = getpath(0) ; 
        file_in.open(actualcpppath, ios_base::in) ; 
        if (!file_in.is_open()) printf("ERR: cannot open file %s\n", actualcpppath.c_str()) ;
        
        std::string line ; 
        std.getline(in, line) ;
        int columns = std::count(line.begin(), line.end(), ',')+1 ; 
        dimension = std::count(line.begin(), line.end(), 'x') ; 
        nparticles = 0 ; 
        while (std::getline(in, line)) {nparticles ++ ; }
        data.resize(columns) ;
        for (auto & v: data) v.resize(nparticles) ;         
        
        file_in.close() ; 
        is_seekable= true ; 
        data.resize(8) ; 
    }
    
    
    int read_timestep (int ts)
    {
        auto filepath = getpath(ts) ;
        std::ifstream in(filepath);
        std::string line;
    
        std::vector<std::string> headers;
        size_t start = 0;
        size_t end;
        std::getline(in, line) ; 
        while ((end = line.find(',', start)) != std::string::npos) 
        {
            headers.emplace_back(line.substr(start, end - start));
            start = end + 1;
        }
        headers.emplace_back(line.substr(start));
        
        int i=0 ; 
        while (std::getline(in, line)) 
        {
            const char* ptr = line.data();
            const char* end = ptr + line.size();

            int j=0 ;
            while (ptr < end) 
            {
                // Skip leading whitespace or delimiters
                while (ptr < end && (*ptr == ',' || std::isspace(*ptr))) ++ptr;
                
                double value;
                auto [p, ec] = std::from_chars(ptr, end, value);

                if (ec == std::errc()) {
                    data[i][j] = value ; 
                    j++ ;
                    ptr = p;
                } else {
                    break; // bad parse, ignore rest of line
                }
            }
            i++ ;
        }
        in.close() ; 
        return 0 ; 
    }    
    
    /*double * get_data(DataValue datavalue, int dd, std::string name="" ) 
    { 
        switch(datavalue) {
            case DataValue::pos : 
                int idx = std::find(header.begin(), header.end(), "x0")-header.begin() ;
                if (idx>=header.size()) printf("ERROR: data not found") ; 
                return &(data[idx+dd][0] ) ;
            case DataValue::vel :                 
                int idx = std::find(header.begin(), header.end(), "x0")-header.begin() ;
                if (idx>=header.size()) printf("ERROR: data not found") ; 
                return &(data[idx+dd][0] ) ;
                return &(data[dimension*1+dd][0] ) ;
            case DataValue::radius : return &(data[dimension*2][0]) ;
            case DataValue::mass : return &(data[dimension*2+1][0]) ;
            
            default : return (nullptr) ; 
        }
    } */
    
    
} ; 

