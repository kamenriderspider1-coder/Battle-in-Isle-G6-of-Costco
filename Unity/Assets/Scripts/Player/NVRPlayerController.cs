using UnityEngine;

namespace NorthVegasRoam
{
    [RequireComponent(typeof(CharacterController))]
    public sealed class NVRPlayerController : MonoBehaviour
    {
        [Header("Movement")]
        [SerializeField] private float walkSpeed = 4.8f;
        [SerializeField] private float sprintSpeed = 7.2f;
        [SerializeField] private float jumpHeight = 1.15f;
        [SerializeField] private float gravity = -22f;
        [Header("Camera")]
        [SerializeField] private Transform cameraPivot;
        [SerializeField] private float mouseSensitivity = 1.8f;
        [SerializeField] private float interactDistance = 4.0f;

        private CharacterController controller;
        private Camera playerCamera;
        private float verticalVelocity;
        private float pitch;
        private NVRPlayerData data;

        private void Awake()
        {
            controller = GetComponent<CharacterController>();
            data = GetComponent<NVRPlayerData>();
            if (data == null) data = gameObject.AddComponent<NVRPlayerData>();
            if (cameraPivot == null)
            {
                var pivot = new GameObject("CameraPivot");
                pivot.transform.SetParent(transform, false);
                pivot.transform.localPosition = new Vector3(0f, 1.55f, 0f);
                cameraPivot = pivot.transform;
            }
            if (playerCamera == null)
            {
                var cameraObject = new GameObject("PlayerCamera");
                cameraObject.transform.SetParent(cameraPivot, false);
                cameraObject.transform.localPosition = new Vector3(0.25f, 0.05f, -3.6f);
                cameraObject.transform.localRotation = Quaternion.Euler(8f, 0f, 0f);
                playerCamera = cameraObject.AddComponent<Camera>();
                playerCamera.fieldOfView = 72f;
                cameraObject.AddComponent<AudioListener>();
            }
        }

        private void Start()
        {
            Cursor.lockState = CursorLockMode.Locked;
            Cursor.visible = false;
        }

        private void Update()
        {
            Look();
            Move();

            if (Input.GetKeyDown(KeyCode.E)) TryInteract();
            if (Input.GetKeyDown(KeyCode.Escape))
            {
                Cursor.lockState = Cursor.lockState == CursorLockMode.Locked ? CursorLockMode.None : CursorLockMode.Locked;
                Cursor.visible = Cursor.lockState == CursorLockMode.None;
            }
        }

        private void Look()
        {
            if (Cursor.lockState != CursorLockMode.Locked) return;
            float yaw = Input.GetAxis("Mouse X") * mouseSensitivity;
            float lookY = Input.GetAxis("Mouse Y") * mouseSensitivity;
            transform.Rotate(Vector3.up * yaw);
            pitch = Mathf.Clamp(pitch - lookY, -72f, 78f);
            cameraPivot.localRotation = Quaternion.Euler(pitch, 0f, 0f);
        }

        private void Move()
        {
            float x = Input.GetAxisRaw("Horizontal");
            float z = Input.GetAxisRaw("Vertical");
            Vector3 direction = (transform.right * x + transform.forward * z).normalized;
            float speed = Input.GetKey(KeyCode.LeftShift) ? sprintSpeed : walkSpeed;

            if (controller.isGrounded && verticalVelocity < 0f) verticalVelocity = -2f;
            if (controller.isGrounded && Input.GetKeyDown(KeyCode.Space))
                verticalVelocity = Mathf.Sqrt(jumpHeight * -2f * gravity);

            verticalVelocity += gravity * Time.deltaTime;
            Vector3 velocity = direction * speed + Vector3.up * verticalVelocity;
            controller.Move(velocity * Time.deltaTime);
        }

        private void TryInteract()
        {
            if (playerCamera == null) return;
            Ray ray = new Ray(playerCamera.transform.position, playerCamera.transform.forward);
            if (Physics.Raycast(ray, out RaycastHit hit, interactDistance))
            {
                var interactable = hit.collider.GetComponentInParent<NVRWorldInteractable>();
                if (interactable != null) interactable.Interact(data);
                else data.SetMessage("No interaction available here.");
            }
        }
    }
}
