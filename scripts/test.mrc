;IRcap8 aa82d5546f87cfbc611ee9165e2ffe2d
; ========================================
; Test rápido de Xhtml.dll
; ========================================

alias testxhtml {
  echo -a ========================================
  echo -a Probando Xhtml.dll
  echo -a ========================================
  echo -a Tu mIRC es: $bits bits
  echo -a .
  
  ; Mantener la DLL cargada en memoria (marcar para no descargar)
  .echo -q $dll(Xhtml.dll, status, mark)
  
  ; Crear ventana de prueba (con -s para permitir redimensionar)
  if ($window(@TestXhtml)) { window -c @TestXhtml }
  window -pdoks @TestXhtml 100 100 900 700
  
  echo -a Ventana creada: @TestXhtml
  echo -a HWND: $window(@TestXhtml).hwnd
  echo -a .
  
  ; Adjuntar WebView2
  var %attach = $dll(Xhtml.dll, attach, $window(@TestXhtml).hwnd)
  echo -a Attach result: %attach
  
  ; Verificar inmediatamente si la instancia existe
  var %status_now = $dll(Xhtml.dll, status, $null)
  echo -a Status inmediato: %status_now
  
  if (ERROR isin %attach) {
    echo -a FALLO: %attach
    echo -a .
    echo -a Posibles causas:
    echo -a 1. WebView2 Runtime no instalado
    echo -a 2. Arquitectura incorrecta (32-bit vs 64-bit)
    halt
  }
  
  echo -a Esperando 3 segundos para que WebView2 se inicialice...
  .timer 1 3 testxhtml.navigate
}

alias testxhtml.navigate {
  echo -a .
  echo -a Verificando estado...
  var %status = $dll(Xhtml.dll, status, $null)
  echo -a Status: %status
  echo -a .
  echo -a Navegando a Google...
  var %nav = $dll(Xhtml.dll, navigate, https://www.google.com)
  echo -a Navigate result: %nav
  
  ; Forzar multiples resize para que WebView2 se renderice
  .timer 1 0.5 dll Xhtml.dll resize $window(@TestXhtml).hwnd
  .timer 1 1 dll Xhtml.dll resize $window(@TestXhtml).hwnd
  .timer 1 1.5 dll Xhtml.dll resize $window(@TestXhtml).hwnd
  .timer 1 2 dll Xhtml.dll resize $window(@TestXhtml).hwnd
  
  if (ERROR !isin %nav) {
    echo -a .
    echo -a ========================================
    echo -a EXITO! Xhtml.dll funciona correctamente
    echo -a ========================================
    echo -a .
    echo -a Comandos disponibles:
    echo -a /testxhtml.back - Ir atrás
    echo -a /testxhtml.forward - Ir adelante
    echo -a /testxhtml.refresh - Recargar
    echo -a /testxhtml.go <url> - Ir a URL
    echo -a /testxhtml.close - Cerrar
    echo -a .
    echo -a La ventana es redimensionable - prueba cambiar su tamaño!
    
    ; Iniciar timer para detectar cambios de tamaño
    .timerTestXhtmlResize 0 0.5 testxhtml.checksize
  }
  else {
    echo -a ERROR: %nav
  }
}

alias testxhtml.back {
  var %result = $dll(Xhtml.dll, goback, $null)
  echo -a Go back: %result
}

alias testxhtml.forward {
  var %result = $dll(Xhtml.dll, goforward, $null)
  echo -a Go forward: %result
}

alias testxhtml.refresh {
  var %result = $dll(Xhtml.dll, refresh, $null)
  echo -a Refresh: %result
}

alias testxhtml.go {
  var %url = $1-
  if (!%url) { var %url = $$?="Ingresa URL:" }
  var %result = $dll(Xhtml.dll, navigate, %url)
  echo -a Navigate to %url $+ : %result
}

alias testxhtml.close {
  var %result = $dll(Xhtml.dll, detach, $null)
  echo -a Detach: %result
  if ($window(@TestXhtml)) { window -c @TestXhtml }
  dll -u Xhtml.dll
  echo -a Ventana cerrada y DLL descargada
}

; Evento para redimensionar automáticamente cuando cambia el tamaño de la ventana
on *:SIGNAL:RESIZE_@TestXhtml: {
  dll Xhtml.dll resize $window(@TestXhtml).hwnd
}

; Timer para detectar cambios de tamaño (mIRC no tiene evento nativo de resize)
alias -l testxhtml.checksize {
  if ($window(@TestXhtml)) {
    var %w = $window(@TestXhtml).w
    var %h = $window(@TestXhtml).h
    if (%w != %testxhtml.lastw || %h != %testxhtml.lasth) {
      set -u0 %testxhtml.lastw %w
      set -u0 %testxhtml.lasth %h
      dll Xhtml.dll resize $window(@TestXhtml).hwnd
    }
  }
  else {
    .timerTestXhtmlResize off
  }
}

; Menu contextual
menu @TestXhtml {
  Atrás: testxhtml.back
  Adelante: testxhtml.forward
  Recargar: testxhtml.refresh
  -
  Ir a URL: testxhtml.go
  -
  Cerrar: testxhtml.close
}
