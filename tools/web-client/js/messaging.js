/**
 * messaging.js
 * Handles regular chat messaging functionality
 */

import { CSS_CLASSES, MESSAGES, WS_STATE } from './constants.js';
import { setStatus, clearStatus } from './utils.js';

/**
 * Initializes messaging functionality
 * @param {Object} elements - DOM elements
 * @param {Object} state - Application state
 */
export function initMessaging(elements, state) {
    const { sendBtn, closeBtn, messageInput, sendStatus } = elements;

    // Send button handler
    sendBtn.addEventListener('click', () => {
        sendMessage(messageInput, sendStatus, state);
    });

    // Enter key handler for message input
    messageInput.addEventListener('keypress', (event) => {
        if (event.key === 'Enter') {
            sendMessage(messageInput, sendStatus, state);
        }
    });

    // Close button handler
    closeBtn.addEventListener('click', () => {
        if (state.ws && state.ws.readyState === WS_STATE.OPEN) {
            state.ws.close();
        }
    });
}

/**
 * Sends a message through the WebSocket
 * @param {HTMLInputElement} messageInput - Input element
 * @param {HTMLElement} sendStatus - Status element
 * @param {Object} state - Application state
 */
function sendMessage(messageInput, sendStatus, state) {
    const message = messageInput.value.trim();

    if (!message) {
        return; // Don't send empty messages
    }

    if (state.ws && state.ws.readyState === WS_STATE.OPEN) {
        try {
            state.ws.send(message);
            messageInput.value = ''; // Clear input after sending
            clearStatus(sendStatus);
        } catch (error) {
            console.error('Error sending message:', error);
            setStatus(sendStatus, MESSAGES.SEND_FAILED, CSS_CLASSES.ERROR);
        }
    } else {
        setStatus(sendStatus, MESSAGES.SEND_FAILED, CSS_CLASSES.ERROR);
    }
}
