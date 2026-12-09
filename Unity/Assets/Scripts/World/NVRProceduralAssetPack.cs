using UnityEngine;

namespace NorthVegasRoam
{
    /// <summary>
    /// Original, runtime-generated art assets for the NorthVegasRoam prototype.
    /// These are editable Unity meshes/primitives, not imported photographs.
    /// </summary>
    public static class NVRProceduralAssetPack
    {
        private static Material body, dark, glass, chrome, lamp, warm, stucco, trim, leaf, cactus, signBlue, signRed, shelf, product;

        public static void Build()
        {
            CreateMaterials();
            BuildTeslaDetail();
            BuildHomeFacadeDetail();
            BuildDesertLandscaping();
            BuildStreetFurniture();
            BuildCostcoDetail();
            BuildStreetSurfaceDetail();
            BuildResidentialArchitectureDetail();
            BuildParkingLotDetail();
        }

        private static Material Mat(string name, Color color, float metallic = 0f, float smooth = .4f)
        {
            Shader shader = Shader.Find("HDRP/Lit") ?? Shader.Find("Standard");
            var m = new Material(shader) { name = name };
            if (m.HasProperty("_BaseColor")) m.SetColor("_BaseColor", color);
            if (m.HasProperty("_Color")) m.SetColor("_Color", color);
            if (m.HasProperty("_Metallic")) m.SetFloat("_Metallic", metallic);
            if (m.HasProperty("_Smoothness")) m.SetFloat("_Smoothness", smooth);
            return m;
        }

        private static void CreateMaterials()
        {
            body = Mat("NVR_Asset_Pearl_Purple_Paint", new Color(.22f,.035f,.42f), .78f, .88f);
            dark = Mat("NVR_Asset_Gloss_Black", new Color(.012f,.016f,.022f), .22f, .72f);
            glass = Mat("NVR_Asset_Tinted_Glass", new Color(.035f,.10f,.14f), .42f, .94f);
            chrome = Mat("NVR_Asset_Brushed_Aluminum", new Color(.48f,.52f,.56f), .86f, .78f);
            lamp = Mat("NVR_Asset_LED_Light", new Color(.82f,.91f,1f), .15f, .9f);
            warm = Mat("NVR_Asset_Warm_Light", new Color(1f,.66f,.28f), .1f, .65f);
            stucco = Mat("NVR_Asset_Stucco_Accent", new Color(.76f,.66f,.53f), 0f, .28f);
            trim = Mat("NVR_Asset_Exterior_Trim", new Color(.19f,.16f,.14f), .05f, .4f);
            leaf = Mat("NVR_Asset_Desert_Sage", new Color(.27f,.34f,.20f), 0f, .22f);
            cactus = Mat("NVR_Asset_Cactus_Green", new Color(.12f,.27f,.16f), 0f, .28f);
            signBlue = Mat("NVR_Asset_Costco_Navy", new Color(.025f,.09f,.30f), .12f, .5f);
            signRed = Mat("NVR_Asset_Costco_Red", new Color(.78f,.025f,.045f), .08f, .48f);
            shelf = Mat("NVR_Asset_Retail_Shelf", new Color(.31f,.34f,.37f), .72f, .65f);
            product = Mat("NVR_Asset_Product_Packaging", new Color(.10f,.24f,.43f), .12f, .45f);
        }

        private static GameObject Cube(string name, Vector3 pos, Vector3 size, Material mat, Transform parent = null)
        {
            var o = GameObject.CreatePrimitive(PrimitiveType.Cube);
            o.name = name;
            o.transform.SetParent(parent, true);
            o.transform.position = pos;
            o.transform.localScale = size;
            o.GetComponent<Renderer>().sharedMaterial = mat;
            return o;
        }

        private static GameObject Cyl(string name, Vector3 pos, Vector3 size, Material mat, Transform parent = null)
        {
            var o = GameObject.CreatePrimitive(PrimitiveType.Cylinder);
            o.name = name;
            o.transform.SetParent(parent, true);
            o.transform.position = pos;
            o.transform.localScale = size;
            o.GetComponent<Renderer>().sharedMaterial = mat;
            return o;
        }

        private static void BuildTeslaDetail()
        {
            Vector3 p = new Vector3(-92f,.75f,-100f);
            var root = new GameObject("NVR_AssetPack_Tesla_Detail_Set");
            // The original body remains the base shell; these pieces add recognizable exterior detail.
            Cube("Tesla_Front_Fascia", p + new Vector3(2.48f,-.02f,0), new Vector3(.12f,.34f,1.72f), dark, root.transform);
            Cube("Tesla_Rear_Diffuser", p + new Vector3(-2.48f,-.24f,0), new Vector3(.13f,.20f,1.78f), dark, root.transform);
            Cube("Tesla_Front_LED_Left", p + new Vector3(2.53f,.19f,-.72f), new Vector3(.045f,.10f,.43f), lamp, root.transform);
            Cube("Tesla_Front_LED_Right", p + new Vector3(2.53f,.19f,.72f), new Vector3(.045f,.10f,.43f), lamp, root.transform);
            Cube("Tesla_Rear_Lamp_Left", p + new Vector3(-2.53f,.12f,-.76f), new Vector3(.045f,.14f,.42f), signRed, root.transform);
            Cube("Tesla_Rear_Lamp_Right", p + new Vector3(-2.53f,.12f,.76f), new Vector3(.045f,.14f,.42f), signRed, root.transform);
            Cube("Tesla_Panoramic_Roof", p + new Vector3(-.10f,1.15f,0), new Vector3(1.75f,.055f,1.48f), dark, root.transform);
            foreach (float side in new[]{-1f,1f})
            {
                Cube("Tesla_Side_Sill", p + new Vector3(0,-.20f,side*1.04f), new Vector3(3.65f,.13f,.10f), dark, root.transform);
                Cube("Tesla_Mirror_Arm", p + new Vector3(1.12f,.60f,side*1.03f), new Vector3(.28f,.07f,.08f), body, root.transform);
                Cube("Tesla_Mirror_Housing", p + new Vector3(1.22f,.67f,side*1.10f), new Vector3(.30f,.14f,.20f), body, root.transform);
                Cube("Tesla_Door_Handle_Front", p + new Vector3(.48f,.25f,side*1.095f), new Vector3(.38f,.045f,.025f), chrome, root.transform);
                Cube("Tesla_Door_Handle_Rear", p + new Vector3(-1.05f,.25f,side*1.095f), new Vector3(.34f,.045f,.025f), chrome, root.transform);
                Cube("Tesla_Window_Beltline", p + new Vector3(-.12f,.72f,side*.91f), new Vector3(2.45f,.045f,.035f), dark, root.transform);
            }
            foreach (float x in new[]{-1.55f,1.55f})
            foreach (float z in new[]{-.99f,.99f})
            {
                Cyl("Tesla_Alloy_Rim", p + new Vector3(x,-.35f,z*1.012f), new Vector3(.39f,.235f,.39f), chrome, root.transform).transform.rotation = Quaternion.Euler(90,0,0);
                Cyl("Tesla_Center_Cap", p + new Vector3(x,-.35f,z*1.025f), new Vector3(.13f,.245f,.13f), dark, root.transform).transform.rotation = Quaternion.Euler(90,0,0);
            }
            // Visible cabin furnishings make the dark glass read as an occupied vehicle.
            Cube("Tesla_Front_Dashboard", p + new Vector3(.82f,.55f,0), new Vector3(.55f,.16f,1.36f), dark, root.transform);
            Cube("Tesla_Center_Display", p + new Vector3(.68f,.70f,0), new Vector3(.07f,.32f,.52f), chrome, root.transform);
            foreach (float z in new[]{-.48f,.48f})
            {
                Cube("Tesla_Front_Seat_Cushion", p + new Vector3(-.18f,.42f,z), new Vector3(.72f,.18f,.48f), dark, root.transform);
                Cube("Tesla_Front_Seat_Back", p + new Vector3(-.53f,.72f,z), new Vector3(.16f,.58f,.48f), dark, root.transform);
            }
            Cube("Tesla_Rear_Seat", p + new Vector3(-1.05f,.43f,0), new Vector3(.72f,.18f,1.18f), dark, root.transform);
            root.transform.position = Vector3.zero;
        }

        private static void BuildHomeFacadeDetail()
        {
            Vector3 h = new Vector3(-115f,0f,-65f);
            var root = new GameObject("NVR_AssetPack_Starting_Home_Details");
            // Architectural trim, porch, window frames, garage hardware and roofline.
            Cube("Home_Front_Entry_Porch", h + new Vector3(1f,.12f,-10.2f), new Vector3(6f,.24f,3.2f), trim, root.transform);
            Cube("Home_Entry_Transom", h + new Vector3(1f,2.35f,-8.82f), new Vector3(1.65f,.28f,.10f), glass, root.transform);
            foreach (float x in new[]{-5f,6f})
            {
                Cube("Home_Window_Frame_Top", h + new Vector3(x,3.08f,-8.82f), new Vector3(3.55f,.13f,.16f), trim, root.transform);
                Cube("Home_Window_Frame_Bottom", h + new Vector3(x,1.32f,-8.82f), new Vector3(3.55f,.13f,.16f), trim, root.transform);
                Cube("Home_Window_Mullion", h + new Vector3(x,2.2f,-8.84f), new Vector3(.10f,1.7f,.13f), trim, root.transform);
                Cube("Home_Window_Sill", h + new Vector3(x,1.25f,-8.98f), new Vector3(3.8f,.12f,.34f), stucco, root.transform);
            }
            for(int i=0;i<3;i++)
            {
                Cube("Garage_Door_Panel_Line", h + new Vector3(15f, .55f+i*.72f,-8.73f), new Vector3(8.55f,.035f,.035f), chrome, root.transform);
            }
            foreach(float x in new[]{11.2f,18.8f})
                Cyl("Garage_Door_Handle", h + new Vector3(x,1.45f,-8.78f), new Vector3(.06f,.06f,.06f), chrome, root.transform);
            Cube("Home_Roof_Eave_Front", h + new Vector3(-1f,7.43f,-6.58f), new Vector3(17.8f,.18f,.38f), trim, root.transform);
            Cube("Home_Second_Floor_Window", h + new Vector3(-1f,5.7f,-6.08f), new Vector3(4.2f,1.45f,.10f), glass, root.transform);
            Cube("Home_Second_Floor_Window_Frame", h + new Vector3(-1f,6.46f,-6.15f), new Vector3(4.5f,.12f,.18f), trim, root.transform);
            // HVAC condenser on the side yard.
            Cube("Home_HVAC_Condenser", h + new Vector3(-12f,.72f,1f), new Vector3(1.35f,1.2f,1.05f), chrome, root.transform);
            Cyl("Home_HVAC_Fan", h + new Vector3(-12f,1.34f,.46f), new Vector3(.65f,.08f,.65f), dark, root.transform);
            root.transform.position = Vector3.zero;
        }

        private static void BuildDesertLandscaping()
        {
            var root = new GameObject("NVR_AssetPack_Desert_Landscaping");
            for(int i=0;i<18;i++)
            {
                float x = -470f + (i*53f);
                float z = (i%2==0) ? 38f : 118f;
                Vector3 b = new Vector3(x,0,z);
                Cyl("Desert_Shrub_Main", b+new Vector3(0,.42f,0), new Vector3(2.6f,.82f,1.7f), leaf, root.transform);
                Cyl("Desert_Shrub_Cluster_A", b+new Vector3(.72f,.38f,.42f), new Vector3(1.4f,.72f,1.25f), leaf, root.transform);
                if(i%3==0)
                {
                    Cyl("Saguaro_Trunk", b+new Vector3(0,2.2f,0), new Vector3(.42f,2.3f,.42f), cactus, root.transform);
                    Cyl("Saguaro_Arm", b+new Vector3(.48f,2.15f,0), new Vector3(.28f,1.05f,.28f), cactus, root.transform);
                    Cyl("Saguaro_Arm_Tip", b+new Vector3(.48f,2.65f,0), new Vector3(.28f,.42f,.28f), cactus, root.transform);
                }
                else
                {
                    Cyl("Desert_Palo_Verde_Trunk", b+new Vector3(0,1.35f,0), new Vector3(.22f,1.4f,.22f), trim, root.transform);
                    for(int j=0;j<5;j++)
                        Cyl("Palo_Verde_Canopy", b+new Vector3(Mathf.Sin(j*1.25f)*1.0f,2.4f+((j%2)*.35f),Mathf.Cos(j*1.25f)*.8f), new Vector3(1.25f,.62f,1.05f), leaf, root.transform);
                }
            }
            root.transform.position = Vector3.zero;
        }

        private static void BuildStreetFurniture()
        {
            var root = new GameObject("NVR_AssetPack_Street_Furniture");
            for(int i=0;i<8;i++)
            {
                float x = -420f + i*118f;
                Vector3 b = new Vector3(x,0,15f);
                Cyl("Streetlight_Pole", b+new Vector3(0,5.4f,0), new Vector3(.16f,5.4f,.16f), chrome, root.transform);
                Cube("Streetlight_Arm", b+new Vector3(.72f,10.55f,0), new Vector3(1.55f,.12f,.14f), chrome, root.transform);
                Cube("Streetlight_LED", b+new Vector3(1.35f,10.48f,0), new Vector3(.48f,.13f,.34f), lamp, root.transform);
                Cube("Streetlight_Base", b+new Vector3(0,.25f,0), new Vector3(.48f,.5f,.48f), trim, root.transform);
            }
            // A small road-name sign cluster at the main cross street.
            Cyl("Road_Sign_Post", new Vector3(-170f,2.0f,-104f), new Vector3(.10f,2f,.10f), chrome, root.transform);
            Cube("Road_Sign_Blue_Panel", new Vector3(-170f,3.35f,-104f), new Vector3(2.6f,.55f,.12f), signBlue, root.transform);
            Cube("Road_Sign_White_Inlay", new Vector3(-170f,3.35f,-104.08f), new Vector3(2.38f,.035f,.025f), lamp, root.transform);
            root.transform.position = Vector3.zero;
        }

        private static void BuildCostcoDetail()
        {
            Vector3 s = new Vector3(210f,0f,180f);
            var root = new GameObject("NVR_AssetPack_Costco_Detail_Set");
            // Facade bands, loading bays, roof parapet, entrance frames and bollards.
            Cube("Costco_Facade_Navy_Band", s+new Vector3(0,13.7f,-31.35f), new Vector3(82f,.55f,.28f), signBlue, root.transform);
            Cube("Costco_Facade_Red_Band", s+new Vector3(0,13.1f,-31.4f), new Vector3(78f,.16f,.22f), signRed, root.transform);
            Cube("Costco_Roof_Parapet_Front", s+new Vector3(0,16.25f,-30.9f), new Vector3(86f,.5f,.6f), shelf, root.transform);
            for(int i=0;i<4;i++)
            {
                float x=-30f+i*20f;
                Cube("Costco_Loading_Bay_Door", s+new Vector3(x,3.0f,31.15f), new Vector3(8f,5.8f,.18f), dark, root.transform);
                for(int j=0;j<5;j++)
                    Cube("Costco_Loading_Door_Rib", s+new Vector3(x-3.2f+j*1.6f,3.0f,31.02f), new Vector3(.055f,5.45f,.04f), chrome, root.transform);
            }
            for(int i=0;i<6;i++)
            {
                float x=-14f+i*5.6f;
                Cyl("Costco_Entrance_Bollard", s+new Vector3(x,.62f,-34.2f), new Vector3(.18f,.62f,.18f), chrome, root.transform);
                Cyl("Costco_Bollard_Red_Cap", s+new Vector3(x,1.18f,-34.2f), new Vector3(.19f,.12f,.19f), signRed, root.transform);
            }
            // Retail aisle: uprights, cross beams, shelf decks and colored boxed goods.
            for(int aisle=0;aisle<4;aisle++)
            {
                float z=-2f+aisle*9f;
                for(int bay=0;bay<5;bay++)
                {
                    float x=-30f+bay*12f;
                    for(int level=0;level<3;level++)
                    {
                        float y=.55f+level*1.25f;
                        Cube("Electronics_Rack_Deck",s+new Vector3(x,y,z),new Vector3(10.5f,.12f,.95f),shelf,root.transform);
                        Cube("Electronics_Rack_Back",s+new Vector3(x,y+.55f,z+.46f),new Vector3(10.5f,1.0f,.08f),dark,root.transform);
                        for(int item=0;item<4;item++)
                        {
                            var box=Cube("Electronics_Product_Box",s+new Vector3(x-4.0f+item*2.55f,y+.48f,z-.08f),new Vector3(1.65f,.78f,.72f),product,root.transform);
                            if((aisle+bay+item)%3==0) box.GetComponent<Renderer>().sharedMaterial=signBlue;
                            else if((aisle+bay+item)%3==1) box.GetComponent<Renderer>().sharedMaterial=signRed;
                        }
                    }
                }
            }
            // Shopping carts staged at the entrance.
            for(int c=0;c<3;c++)
            {
                Vector3 cart=s+new Vector3(-12f+c*2.2f,.55f,-39f);
                Cube("Shopping_Cart_Basket",cart+new Vector3(0,.42f,0),new Vector3(1.25f,.58f,.78f),chrome,root.transform);
                Cube("Shopping_Cart_Handle",cart+new Vector3(-.72f,.76f,0),new Vector3(.12f,.08f,.86f),dark,root.transform);
                foreach(float dx in new[]{-.48f,.48f})
                foreach(float dz in new[]{-.30f,.30f})
                    Cyl("Shopping_Cart_Wheel",cart+new Vector3(dx,-.22f,dz),new Vector3(.16f,.10f,.16f),dark,root.transform);
            }
            root.transform.position = Vector3.zero;
        }
    }
}
