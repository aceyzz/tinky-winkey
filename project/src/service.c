#include "tinky.h"

t_service_handles *scm_connect(DWORD access)
{
	t_service_handles *handles = malloc(sizeof(t_service_handles));
	if (!handles)
		return NULL;

	handles->scm = OpenSCManagerA(NULL, NULL, access);
	if (!handles->scm) {
		free(handles);
		return NULL;
	}
	handles->service = NULL;
	return handles;
}

void scm_disconnect(t_service_handles *handles)
{
	if (!handles)
		return;
	if (handles->service)
		CloseServiceHandle(handles->service);
	if (handles->scm)
		CloseServiceHandle(handles->scm);
	free(handles);
}

BOOL scm_open_service(t_service_handles *handles, DWORD access, SC_HANDLE *service)
{
	if (!handles || !handles->scm || !service)
		return FALSE;

	*service = OpenServiceA(handles->scm, SERVICE_NAME, access);
	return *service != NULL;
}

BOOL install_service(void)
{
	char path[MAX_PATH];
	t_service_handles *handles;
	SC_HANDLE service;

	if (!GetModuleFileNameA(NULL, path, MAX_PATH))
		return FALSE;

	handles = scm_connect(SC_MANAGER_CREATE_SERVICE);
	if (!handles)
		return FALSE;

	service = CreateServiceA(
		handles->scm, SERVICE_NAME, SERVICE_NAME,
		SERVICE_ALL_ACCESS, SERVICE_WIN32_OWN_PROCESS,
		SERVICE_DEMAND_START, SERVICE_ERROR_NORMAL,
		path, NULL, NULL, NULL, NULL, NULL
	);

	if (service) {
		printf("Service {%s} installed successfully.\n", SERVICE_NAME);
		CloseServiceHandle(service);
		scm_disconnect(handles);
		return TRUE;
	}

	scm_disconnect(handles);
	return FALSE;
}

BOOL start_service(void)
{
	t_service_handles *handles;
	SC_HANDLE service;
	BOOL result;

	handles = scm_connect(SC_MANAGER_CONNECT);
	if (!handles)
		return FALSE;

	if (!scm_open_service(handles, SERVICE_START, &service)) {
		scm_disconnect(handles);
		return FALSE;
	}

	result = StartServiceA(service, 0, NULL);
	if (result)
		printf("Service {%s} started successfully.\n", SERVICE_NAME);

	scm_disconnect(handles);
	return result;
}

BOOL stop_service(void)
{
	t_service_handles *handles;
	SC_HANDLE service;
	SERVICE_STATUS status;
	BOOL result;

	handles = scm_connect(SC_MANAGER_CONNECT);
	if (!handles)
		return FALSE;

	if (!scm_open_service(handles, SERVICE_STOP, &service)) {
		scm_disconnect(handles);
		return FALSE;
	}

	result = ControlService(service, SERVICE_CONTROL_STOP, &status);
	if (result)
		printf("Service {%s} stopped successfully.\n", SERVICE_NAME);

	scm_disconnect(handles);
	return result;
}

BOOL delete_service(void)
{
	t_service_handles *handles;
	SC_HANDLE service;
	BOOL result;

	handles = scm_connect(SC_MANAGER_CONNECT);
	if (!handles)
		return FALSE;

	if (!scm_open_service(handles, DELETE, &service)) {
		scm_disconnect(handles);
		return FALSE;
	}

	result = DeleteService(service);
	if (result)
		printf("Service {%s} deleted successfully.\n", SERVICE_NAME);

	scm_disconnect(handles);
	return result;
}
