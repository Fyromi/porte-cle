// Comportement d'application (avec css/app.css) : pas de zoom à deux doigts.
// Safari sur iPhone passe outre « user-scalable=no » ; bloquer son événement
// « gesturestart » (le pincement) l'empêche de zoomer.
export function empecherZoom() {
  document.addEventListener("gesturestart", (e) => e.preventDefault());
}
