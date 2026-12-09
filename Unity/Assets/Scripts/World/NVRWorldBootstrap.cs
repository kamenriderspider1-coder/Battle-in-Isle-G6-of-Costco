using UnityEngine;
using UnityEngine.Rendering;

namespace NorthVegasRoam
{
    public sealed class NVRWorldBootstrap : MonoBehaviour
    {
        private Material asphalt, concrete, stucco, roof, glass, purple, rubber, grass, white, blue, red, metal;

        [RuntimeInitializeOnLoadMethod(RuntimeInitializeLoadType.AfterSceneLoad)]
        private static void EnsureWorld()
        {
            if (FindObjectOfType<NVRWorldBootstrap>() != null) return;
            var root = new GameObject("NorthVegasRoam_World");
            root.AddComponent<NVRWorldBootstrap>();
        }

        private void Awake()
        {
            CreateMaterials();
            BuildEnvironment();
            BuildStartingHome();
            BuildTeslaPrototype();
            BuildCostco();
            BuildNeighborhood();
            BuildPlayer();
            SetupLighting();
            NVRProceduralAssetPack.Build();
        }

        private Material MakeMaterial(string name, Color color, float metallic = 0f, float smoothness = 0.35f)
        {
            Shader shader = Shader.Find("HDRP/Lit") ?? Shader.Find("Standard");
            var material = new Material(shader) { name = name };
            if (material.HasProperty("_BaseColor")) material.SetColor("_BaseColor", color);
            if (material.HasProperty("_Color")) material.SetColor("_Color", color);
            if (material.HasProperty("_Metallic")) material.SetFloat("_Metallic", metallic);
            if (material.HasProperty("_Smoothness")) material.SetFloat("_Smoothness", smoothness);
            return material;
        }

        private void CreateMaterials()
        {
            asphalt = MakeMaterial("Road_Asphalt", new Color(.055f,.06f,.065f), .05f, .22f);
            concrete = MakeMaterial("Concrete", new Color(.42f,.42f,.40f), .02f, .25f);
            stucco = MakeMaterial("Desert_Stucco", new Color(.68f,.60f,.48f), 0f, .2f);
            roof = MakeMaterial("Roof_Tile", new Color(.19f,.16f,.14f), 0f, .25f);
            glass = MakeMaterial("Tinted_Glass", new Color(.045f,.12f,.16f), .35f, .85f);
            purple = MakeMaterial("Tesla_Deep_Purple", new Color(.19f,.025f,.36f), .72f, .82f);
            rubber = MakeMaterial("Tire_Rubber", new Color(.018f,.02f,.022f), 0f, .18f);
            grass = MakeMaterial("Desert_Landscape", new Color(.22f,.25f,.15f), 0f, .15f);
            white = MakeMaterial("Paint_White", new Color(.88f,.87f,.81f), .12f, .55f);
            blue = MakeMaterial("Costco_Blue", new Color(.025f,.08f,.28f), .15f, .5f);
            red = MakeMaterial("Costco_Red", new Color(.68f,.025f,.035f), .1f, .4f);
            metal = MakeMaterial("Brushed_Metal", new Color(.34f,.36f,.38f), .8f, .72f);
        }

        private GameObject Block(string name, Vector3 position, Vector3 scale, Material material, Transform parent = null)
        {
            var obj = GameObject.CreatePrimitive(PrimitiveType.Cube);
            obj.name = name;
            obj.transform.SetParent(parent, false);
            obj.transform.position = position;
            obj.transform.localScale = scale;
            obj.GetComponent<Renderer>().sharedMaterial = material;
            return obj;
        }

        private GameObject Cylinder(string name, Vector3 position, Vector3 scale, Material material, Transform parent = null)
        {
            var obj = GameObject.CreatePrimitive(PrimitiveType.Cylinder);
            obj.name = name;
            obj.transform.SetParent(parent, false);
            obj.transform.position = position;
            obj.transform.localScale = scale;
            obj.GetComponent<Renderer>().sharedMaterial = material;
            return obj;
        }

        private void Interactable(GameObject target, NVRInteractionType type, string label, string item = "Gaming accessory", double price = 129.99)
        {
            var component = target.AddComponent<NVRWorldInteractable>();
            component.Configure(type, label, item, price);
        }

        private void BuildEnvironment()
        {
            Block("Desert_Terrain_Base", new Vector3(0,-1.2f,0), new Vector3(1200,2,1200), grass);
            Block("Guild_Ct_Street", new Vector3(0,-.15f,0), new Vector3(1200,.3f,18), asphalt);
            Block("North_Sidewalk", new Vector3(0,.03f,11), new Vector3(1200,.25f,2.2f), concrete);
            Block("South_Sidewalk", new Vector3(0,.03f,-11), new Vector3(1200,.25f,2.2f), concrete);
            for (int i=-12; i<=12; i++)
                Block("Lane_Dash_"+i, new Vector3(i*48f,.02f,0), new Vector3(13,.04f,.22f), white);
            Block("Cross_Street", new Vector3(-170,-.12f,-120), new Vector3(18,.3f,520), asphalt);
            Block("Crosswalk_North", new Vector3(-170,.05f,-35), new Vector3(20,.05f,5), white);
        }

        private void BuildStartingHome()
        {
            Vector3 h = new Vector3(-115,-.0f,-65);
            Block("Starting_Home_First_Floor", h+new Vector3(0,2,0), new Vector3(21,4,17), stucco);
            Block("Starting_Home_Second_Floor", h+new Vector3(-1,5.8f,1), new Vector3(16,3.6f,14), stucco);
            Block("Starting_Home_Roof", h+new Vector3(-1,7.7f,1), new Vector3(17,.45f,15), roof);
            Block("Three_Car_Garage", h+new Vector3(15,1.7f,-2), new Vector3(10,3.4f,13), stucco);
            var garage = Block("Garage_Door_Interactable", h+new Vector3(15,1.45f,-8.6f), new Vector3(8.8f,2.8f,.18f), white);
            Interactable(garage,NVRInteractionType.GarageDoor,"Garage door control");
            Block("Front_Door", h+new Vector3(1,1.1f,-8.7f), new Vector3(1.4f,2.2f,.16f), roof);
            Block("Front_Window_Left", h+new Vector3(-5,2.2f,-8.72f), new Vector3(3.3f,1.6f,.12f), glass);
            Block("Front_Window_Right", h+new Vector3(6,2.2f,-8.72f), new Vector3(3.3f,1.6f,.12f), glass);
            Block("Driveway", h+new Vector3(12,.05f,-17), new Vector3(12,.12f,18), concrete);
            Cylinder("Tesla_Charging_Station", h+new Vector3(21,1.1f,2), new Vector3(.32f,1.1f,.32f), metal);
        }

        private void BuildTeslaPrototype()
        {
            Vector3 p = new Vector3(-92,.75f,-100);
            bool useRoadster = NVRSessionSettings.PlayerCount == 2;
            string modelName = useRoadster ? "Tesla_Roadster" : "Tesla_Model_S_Plaid";
            var car = new GameObject("Purple_" + modelName + "_Starting_Vehicle");

            // The two-player local split-screen preset gets the low, two-seat Roadster.
            // Sessions with more than two players get the longer four-door Model S Plaid.
            float length = useRoadster ? 4.15f : 4.98f;
            float width = useRoadster ? 1.86f : 1.96f;
            float bodyHeight = useRoadster ? .48f : .62f;
            float cabinLength = useRoadster ? 1.72f : 2.72f;
            float cabinHeight = useRoadster ? .56f : .78f;
            Block(modelName + "_Main_Body",p,new Vector3(length,bodyHeight,width),purple,car.transform);
            Block(modelName + "_Cabin",p+new Vector3(-.12f,bodyHeight*.5f+cabinHeight*.5f,0),
                new Vector3(cabinLength,cabinHeight,width*.80f),glass,car.transform);
            Block(modelName + "_Hood",p+new Vector3(length*.31f,.16f,0),
                new Vector3(length*.30f,.22f,width*.96f),purple,car.transform);
            Block(modelName + "_Rear",p+new Vector3(-length*.39f,.13f,0),
                new Vector3(length*.19f,.22f,width*.96f),purple,car.transform);

            float axle = useRoadster ? 1.32f : 1.55f;
            foreach (float x in new[]{-axle,axle})
            foreach (float z in new[]{-width*.49f,width*.49f})
                Cylinder(modelName + "_Wheel",p+new Vector3(x,-.34f,z),
                    new Vector3(.68f,.22f,.68f),rubber,car.transform).transform.rotation=Quaternion.Euler(90,0,0);

            var key = Cylinder("Tesla_Key_Pickup",p+new Vector3(0,1.4f,-2.3f),new Vector3(.12f,.12f,.12f),metal);
            Interactable(key,NVRInteractionType.TeslaKey,"Starting Tesla key");
            Block(modelName + "_Interior_Dashboard",p+new Vector3(.18f,.48f,0),
                new Vector3(.55f,.14f,width*.62f),metal,car.transform);
            car.AddComponent<Rigidbody>().mass = useRoadster ? 1320f : 2050f;
            car.AddComponent<NVRVehicleController>();
            Debug.Log("[NorthVegasRoam] Starting vehicle selected: " + modelName +
                " for " + NVRSessionSettings.PlayerCount + " player(s).");
        }

        private void BuildCostco()
        {
            Vector3 s = new Vector3(210,0,180);
            Block("Costco_Warehouse",s+new Vector3(0,8,0),new Vector3(85,16,62),concrete);
            Block("Costco_Front_Sign",s+new Vector3(0,15,-31.5f),new Vector3(42,4,.5f),blue);
            Block("Costco_Red_Sign_Stripe",s+new Vector3(0,12.6f,-31.8f),new Vector3(38,.35f,.2f),red);
            Block("Costco_Entrance_Glass",s+new Vector3(0,2,-31.6f),new Vector3(18,4,.3f),glass);
            Block("Costco_Parking_Lot",s+new Vector3(0,-.1f,-65),new Vector3(120,.2f,60),asphalt);
            for(int i=-5;i<=5;i++)
                Block("Costco_Parking_Line_"+i,s+new Vector3(i*9,.03f,-65),new Vector3(.16f,.05f,52),white);
            var checkout=Block("Costco_Electronics_Checkout",s+new Vector3(20,1.1f,-20),new Vector3(5,2.2f,2),metal);
            Interactable(checkout,NVRInteractionType.CostcoCheckout,"Buy gaming accessory","Gaming accessory",129.99);
            for(int i=0;i<6;i++)
            {
                Block("Electronics_Aisle_Shelf_"+i,s+new Vector3(-28+i*9,1.8f,4),new Vector3(6,.25f,2),metal);
                for(int j=0;j<4;j++) Block("Display_Box_"+i+"_"+j,s+new Vector3(-30+i*9+j*1.4f,2.7f,4),new Vector3(1,.9f,1.3f),blue);
            }
        }

        private void BuildNeighborhood()
        {
            for(int i=0;i<14;i++)
            {
                float x=-420+i*62;
                Vector3 home=new Vector3(x,0,75+(i%2)*45);
                Block("Residential_House_"+i,home+new Vector3(0,2,0),new Vector3(20,4,15),stucco);
                Block("Residential_Roof_"+i,home+new Vector3(0,4.3f,0),new Vector3(21,.5f,16),roof);
                Cylinder("Desert_Tree_Trunk_"+i,home+new Vector3(15,1.4f,-10),new Vector3(.45f,1.4f,.45f),roof);
                var crown=Cylinder("Desert_Tree_Crown_"+i,home+new Vector3(15,3.2f,-10),new Vector3(2.2f,1.6f,2.2f),grass);
            }
        }

        private void BuildPlayer()
        {
            var player=new GameObject("Player");
            player.transform.position=new Vector3(-92,2,-112);
            player.AddComponent<CharacterController>();
            player.AddComponent<NVRPlayerData>();
            player.AddComponent<NVRPlayerController>();
        }

        private void SetupLighting()
        {
            var sunObject=new GameObject("Nevada_Sun");
            var sun=sunObject.AddComponent<Light>();
            sun.type=LightType.Directional;
            sun.intensity=3.0f;
            sun.color=new Color(1f,.91f,.78f);
            sun.shadows=LightShadows.Soft;
            sunObject.transform.rotation=Quaternion.Euler(38,-32,0);
            RenderSettings.ambientMode=AmbientMode.Skybox;
            RenderSettings.ambientIntensity=1.0f;
            RenderSettings.fog=true;
            RenderSettings.fogColor=new Color(.68f,.62f,.52f);
            RenderSettings.fogDensity=.00035f;
        }
    }
}
