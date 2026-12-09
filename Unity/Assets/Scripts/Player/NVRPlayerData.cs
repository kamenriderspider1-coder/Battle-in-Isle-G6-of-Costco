using System.Collections.Generic;
using UnityEngine;

namespace NorthVegasRoam
{
    public sealed class NVRPlayerData : MonoBehaviour
    {
        [field: SerializeField] public double CostcoBalance { get; private set; } = 600000.0;
        [field: SerializeField] public bool HasStartingTeslaKey { get; private set; } = true;
        public IReadOnlyList<string> Inventory => inventory;
        [SerializeField] private List<string> inventory = new List<string> { "StartingTeslaKey", "GarageOpener" };

        public void SetMessage(string message)
        {
            Debug.Log("[NorthVegasRoam] " + message);
        }

        public bool Purchase(string item, double price)
        {
            if (price <= 0 || CostcoBalance < price)
            {
                SetMessage("Purchase declined. Check your available balance.");
                return false;
            }
            CostcoBalance -= price;
            inventory.Add(item);
            SetMessage($"Purchased {item} for ${price:N2}. Remaining balance: ${CostcoBalance:N2}.");
            return true;
        }

        public void GrantTeslaKey()
        {
            HasStartingTeslaKey = true;
            if (!inventory.Contains("StartingTeslaKey")) inventory.Add("StartingTeslaKey");
            SetMessage("Starting Tesla key added to inventory.");
        }
    }
}
