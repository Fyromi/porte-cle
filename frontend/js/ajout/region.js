// Étapes 1 et 2 : la région, puis le type de ligne (Métro, RER, Train,
// Tram, Bus). Une région est un "réseau" pour le backend (/api/reseaux) :
// son id devient la source du panneau.
import { el } from "../dom.js";
import { lire } from "../api.js";
import { zoneChargee } from "./zone.js";

export function etapeRegions(choisir) {
  return zoneChargee("onglets", async () => {
    const regions = await lire("/api/reseaux");
    return regions.map((r) => el("button", { type: "button", onclick: () => choisir(r) }, r.nom));
  });
}

export function etapeTypes(region, choisir) {
  return el("div", { class: "onglets" },
    region.onglets.map((o) => el("button", { type: "button", onclick: () => choisir(o) }, o.nom)));
}
