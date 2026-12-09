using UnityEngine;

namespace NorthVegasRoam
{
    public enum NVRInteractionType { Information, CostcoCheckout, TeslaKey, GarageDoor }

    public sealed class NVRWorldInteractable : MonoBehaviour
    {
        [SerializeField] private NVRInteractionType interactionType;
        [SerializeField] private string displayName = "Interact";
        [SerializeField] private string itemName = "Gaming accessory";
        [SerializeField] private double itemPrice = 129.99;
        private bool garageOpen;

        public void Configure(NVRInteractionType type, string label, string item = "Gaming accessory", double price = 129.99)
        {
            interactionType = type;
            displayName = label;
            itemName = item;
            itemPrice = price;
        }

        public void Interact(NVRPlayerData player)
        {
            if (player == null) return;
            switch (interactionType)
            {
                case NVRInteractionType.CostcoCheckout:
                    player.Purchase(itemName, itemPrice);
                    break;
                case NVRInteractionType.TeslaKey:
                    player.GrantTeslaKey();
                    break;
                case NVRInteractionType.GarageDoor:
                    garageOpen = !garageOpen;
                    player.SetMessage(garageOpen ? "Garage door opening." : "Garage door closing.");
                    break;
                default:
                    player.SetMessage(displayName);
                    break;
            }
        }
    }
}
