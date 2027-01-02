#include <iostream>

#include "merchant_simulator.h"

int main(){

    std::cout << "Merchant simulator start" << std::endl;

    // std::string payload[] =
    // "0200"
    // "723C040001C08008"          // Primary bitmap
    // "16" "1234567890123456"     // DE2
    // "000000"                    // DE3
    // "000000001000"              // DE4
    // "1227123456"                // DE7
    // "123456"                    // DE11
    // "123456"                    // DE12
    // "1227"                      // DE13
    // "2912"                      // DE14: expiry
    // "012"                       // DE22: POS entry mode
    // "000"                       // DE40
    // "TERM0001"                  // DE41
    // "MERCHANT0000001"           // DE42: merchant ID
    // "840"                       // DE49
    // "003" "000";                // DE61


    // std::string reversal_payload =
    // "0400"
    // "F23C040001C08038"                  // Primary bitmap
    // "0000004000000000"                  // Secondary bitmap: DE90
    // "16" "1234567890123456"             // DE2
    // "000000"                            // DE3
    // "000000001000"                      // DE4
    // "1227123500"                        // DE7
    // "123457"                            // DE11: reversal's own STAN
    // "123500"                            // DE12
    // "1227"                              // DE13
    // "2912"                              // DE14
    // "012"                               // DE22
    // "000"                               // DE40
    // "TERM0001"                          // DE41
    // "MERCHANT0000001"                   // DE42
    // "840"                               // DE49
    // "003" "000"                         // DE59
    // "003" "207"                         // DE60: cancellation
    // "003" "000"                         // DE61
    // "0200" "123456"                     // DE90: original MTI and STAN
    // "261227" "123456"                   // Original date and time
    // "000000" "000000" "000000" "00";    // Remaining 20 digits

    //StartTCPClient(payload);
    
    return 0;
}