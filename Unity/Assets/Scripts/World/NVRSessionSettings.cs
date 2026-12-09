namespace NorthVegasRoam
{
    /// <summary>
    /// Session-level player count used to choose the starting Tesla.
    /// The lobby/network layer should call ConfigurePlayerCount when its
    /// player roster changes, before the world is bootstrapped.
    /// </summary>
    public static class NVRSessionSettings
    {
        // Default to the requested two-player split-screen setup.
        public static int PlayerCount { get; private set; } = 2;

        public static void ConfigurePlayerCount(int playerCount)
        {
            PlayerCount = playerCount < 1 ? 1 : playerCount;
        }

        public static string StartingTeslaModel
        {
            get
            {
                if (PlayerCount == 2) return "Tesla Roadster";
                if (PlayerCount > 2) return "Tesla Model S Plaid";
                return "Tesla Roadster";
            }
        }
    }
}
