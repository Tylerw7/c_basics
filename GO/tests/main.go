package main

import (
	"net/http"
)

const PORT = ":8080"

func main() {
	http.Handle("/", http.FileServer(http.Dir("/var/www")))
	http.ListenAndServe(PORT, nil)
}
