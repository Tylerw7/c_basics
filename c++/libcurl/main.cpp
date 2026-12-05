#include <iostream>
#include <curl/curl.h>

int main()
{

    CURL* curl = curl_easy_init();

    if (curl) {
        curl_easy_setopt(curl, CURLOPT_URL, "https://api.github.com");

        CURLcode result = curl_easy_perform(curl);

        if (result != CURLE_OK) {
            std::cerr << "Error: "
                      << curl_easy_strerror(result) << '\n';
        }

        curl_easy_cleanup(curl);
    }
    return 0;
}