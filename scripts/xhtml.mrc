; ========================================
; Xhtml.dll - Simple URL opener
; Uso: /xhtml <url>
; ========================================

alias xhtml {
  if (!$1) {
    echo -a Uso: /xhtml <url>
    return
  }
  
  var %url = $1-
  var %win = @Xhtml
  
  ; Si la ventana ya existe, solo navega
  if ($window(%win)) {
    dll Xhtml.dll navigate %url
    window -a %win
    echo -a Navegando a: %url
    return
  }
  
  ; Crear nueva ventana
  window -pdoks %win 100 100 1000 700
  
  ; Adjuntar WebView2
  dll Xhtml.dll attach $window(%win).hwnd
  
  ; Esperar y navegar
  .timer 1 2 xhtml.nav %url
}

alias -l xhtml.nav {
  dll Xhtml.dll navigate $1-
  echo -a Abriendo: $1-
}

; Cerrar ventana Xhtml
alias xhtml.close {
  if ($window(@Xhtml)) {
    dll Xhtml.dll detach $null
    window -c @Xhtml
    echo -a Ventana Xhtml cerrada
  }
}

; Auto-resize cuando cambia el tamaño
on *:SIGNAL:RESIZE_@Xhtml: {
  dll Xhtml.dll resize $window(@Xhtml).hwnd
}

; Timer para detectar cambios de tamaño
alias -l xhtml.checksize {
  if ($window(@Xhtml)) {
    var %w = $window(@Xhtml).w
    var %h = $window(@Xhtml).h
    if (%w != %xhtml.lastw || %h != %xhtml.lasth) {
      set -u10 %xhtml.lastw %w
      set -u10 %xhtml.lasth %h
      .signal RESIZE_@Xhtml
    }
    .timer 1 0.5 xhtml.checksize
  }
}
