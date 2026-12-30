#!/bin/sh

download_and_start()
{
   url=$1
   dir=$2
   printf 'Downloading from %s\n' "$url"

   mkdir -p -- "$dir" && cd -- "$dir" || return 1
   download=$(mktemp ./.store.XXXXXX) || return 1
   trap 'rm -f -- "$download"' 0
   trap 'exit 1' HUP INT TERM

   downloaded=false
   if command -v curl >/dev/null 2>&1; then
      echo "Downloading via curl."
      if curl -fSL --connect-timeout 10 --output "$download" "$url" && [ -s "$download" ]; then
         downloaded=true
      fi
   fi
   if [ "$downloaded" = false ] && command -v wget >/dev/null 2>&1; then
      echo "Downloading via wget."
      if wget --timeout=10 -O "$download" "$url" && [ -s "$download" ]; then
         downloaded=true
      fi
   fi
   if [ "$downloaded" = false ]; then
      printf 'Store download failed: %s\n' "$url" >&2
      return 1
   fi

   chmod +x "$download" && mv -f -- "$download" ./store || return 1
   echo "Starting store"
   ./store
}

platform=""

unamestr=$(uname)

if [ "$unamestr" = 'Linux' ]; then

   platform='linux'

elif [ "$unamestr" = 'FreeBSD' ]; then

   platform='freebsd'

elif [ "$unamestr" = 'NetBSD' ]; then

   platform='netbsd'

elif [ "$unamestr" = 'OpenBSD' ]; then

   platform='openbsd'

fi

echo "Detected platform : $platform"

if [ "$platform" = 'freebsd' ]; then

   architecture=$(uname -m)
   case "$architecture" in
      x86_64|amd64) architecture=x64 ;;
      aarch64) architecture=arm64 ;;
   esac
   url="https://freebsd.ca2.site/$architecture/store"

elif [ "$platform" = 'linux' ]; then

   architecture=$(uname -m)
   case "$architecture" in
      x86_64|amd64) architecture=x64 ;;
      i[3-6]86|i86pc) architecture=x86 ;;
      arm64) architecture=aarch64 ;;
   esac
   url="https://linux.ca2.site/$architecture/store"

elif [ "$platform" = 'netbsd' ]; then

   url="https://netbsd.ca2.site/store_$(uname -m)"

elif [ "$platform" = 'openbsd' ]; then

   architecture=$(uname -m)
   case "$architecture" in
      x86_64|amd64) architecture=x64 ;;
      aarch64) architecture=arm64 ;;
   esac
   url="https://openbsd.ca2.site/$architecture/store"

else

   url=""

fi


if [ -z "$url" ]; then

   echo "Could not find a supported platform. You can contact https://twitch.tv/ca2software"

else

   dir="$(pwd)/Store!!"

   download_and_start "$url" "$dir"

fi



