#!/bin/bash

# Directorio de destino
DESTINO="/home/obijuan/Develop/iearobotics-site/svn"

# Ruta absoluta del directorio actual
ORIGEN_BASE="$(pwd)"

# Crear el directorio de destino si no existe
mkdir -p "$DESTINO"

# Recorrer todos los subdirectorios del directorio actual
for dir in */; do
    # Comprobar que el patrón encontró al menos un directorio
    [ -d "$dir" ] || continue

    # Eliminar la barra inclinada final del nombre del directorio
    repo="${dir%/}"
    
    # Construir la URL absoluta con file://
    repo_url="file://${ORIGEN_BASE}/${repo}"

    echo "Exportando repositorio: $repo_url -> $DESTINO/$repo"
    
    # Exportar forzando la sobrescritura si ya existe el destino
    svn export --force "$repo_url" "$DESTINO/$repo"
done

echo "¡Proceso finalizado!"
