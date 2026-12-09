#if UNITY_EDITOR
using UnityEditor;
using UnityEditor.SceneManagement;
using UnityEngine;
using UnityEngine.SceneManagement;

namespace NorthVegasRoam.Editor
{
    public static class NVRCreateStarterScene
    {
        [MenuItem("NorthVegasRoam/Create Starter Scene")]
        public static void Create()
        {
            var scene = EditorSceneManager.NewScene(NewSceneSetup.EmptyScene, NewSceneMode.Single);
            var world = new GameObject("NorthVegasRoam_World");
            world.AddComponent<NVRWorldBootstrap>();
            EditorSceneManager.SaveScene(scene, "Assets/Scenes/NorthVegasRoam.unity");
            AssetDatabase.SaveAssets();
            Debug.Log("Created Assets/Scenes/NorthVegasRoam.unity. Press Play to test the initial blockout.");
        }
    }
}
#endif
