using UnityEngine;

namespace NorthVegasRoam
{
    [RequireComponent(typeof(Rigidbody))]
    public sealed class NVRVehicleController : MonoBehaviour
    {
        [Header("Wheel colliders: front left, front right, rear left, rear right")]
        [SerializeField] private WheelCollider[] wheels = new WheelCollider[4];
        [SerializeField] private Transform[] wheelVisuals = new Transform[4];
        [SerializeField] private float motorTorque = 1800f;
        [SerializeField] private float brakeTorque = 3200f;
        [SerializeField] private float maxSteerAngle = 30f;
        [SerializeField] private float maxSpeedKph = 190f;

        private Rigidbody body;
        private bool playerInControl;

        private void Awake()
        {
            body = GetComponent<Rigidbody>();
            body.mass = 2050f;
            body.centerOfMass = new Vector3(0f, -0.45f, 0.05f);
            body.interpolation = RigidbodyInterpolation.Interpolate;
        }

        public void SetPlayerControl(bool enabled) => playerInControl = enabled;

        private void FixedUpdate()
        {
            if (!playerInControl || wheels == null || wheels.Length < 4) return;
            float throttle = Input.GetAxis("Vertical");
            float steering = Input.GetAxis("Horizontal");
            bool braking = Input.GetKey(KeyCode.Space);
            float speedKph = body.linearVelocity.magnitude * 3.6f;

            wheels[0].steerAngle = steering * maxSteerAngle;
            wheels[1].steerAngle = steering * maxSteerAngle;
            float torque = speedKph < maxSpeedKph ? throttle * motorTorque : 0f;

            for (int i = 0; i < wheels.Length; i++)
            {
                wheels[i].motorTorque = i >= 2 ? torque : 0f;
                wheels[i].brakeTorque = braking ? brakeTorque : 0f;
                if (i < wheelVisuals.Length && wheelVisuals[i] != null)
                {
                    wheels[i].GetWorldPose(out Vector3 position, out Quaternion rotation);
                    wheelVisuals[i].SetPositionAndRotation(position, rotation);
                }
            }
        }
    }
}
